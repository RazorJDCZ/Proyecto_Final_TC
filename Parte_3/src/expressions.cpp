#include "translation.hpp"

#include <algorithm>
#include <iterator>
#include <limits>
#include <utility>

namespace py2cpp {
namespace {

std::string_view spelling(Op op) {
    switch (op) {
        case Op::add: return "+";
        case Op::subtract: return "-";
        case Op::multiply: return "*";
        case Op::divide: case Op::floor_divide: return "/";
        case Op::less: return "<";
        case Op::less_equal: return "<=";
        case Op::greater: return ">";
        case Op::greater_equal: return ">=";
        case Op::equal: return "==";
        case Op::not_equal: return "!=";
        case Op::logical_and: return "&&";
        case Op::logical_or: return "||";
    }
    throw std::logic_error("operador desconocido");
}

bool comparison_op(Op op) {
    return op == Op::less || op == Op::less_equal || op == Op::greater ||
           op == Op::greater_equal || op == Op::equal || op == Op::not_equal;
}

std::string infix(const std::string& left, std::string_view op, const std::string& right) {
    return "(" + left + " " + std::string(op) + " " + right + ")";
}

void gather(Expression& left, Expression& right, int indent = 0) {
    std::move(right.reads.begin(), right.reads.end(), std::back_inserter(left.reads));
    append_code(left.preparation, std::move(right.preparation), indent);
}

}  // namespace

void append_code(Code& destination, Code source, int offset) {
    for (auto& line : source) {
        line.indent += offset;
        destination.push_back(std::move(line));
    }
}

Expression checked(Expression value) {
    if (value.minimum_magnitude) {
        throw TranslationError(ErrorKind::lexical, value.line, "literal entero positivo fuera de 64 bits");
    }
    return value;
}

Expression condition(Expression value) {
    value = checked(std::move(value));
    if (value.type != Type::boolean) {
        value.code = infix(value.code, "!=", "0LL");
        value.type = Type::boolean;
        value.nonnegative = true;
        value.negative = false;
        ++value.depth;
    }
    return value;
}

void Translation::compact(Expression& value) {
    if (value.depth >= 40) {
        const auto name = temporary(value.type);
        value.preparation.push_back({0, name + " = " + value.code + ";"});
        value.code = name;
        value.depth = 0;
    }
}

Expression Translation::negate(Expression value) {
    if (value.minimum_magnitude) {
        value.minimum_magnitude = false;
        value.code = "(-9223372036854775807LL - 1LL)";
        value.nonnegative = false;
        value.negative = true;
        value.probe = constant(std::numeric_limits<std::int64_t>::min());
        return value;
    }
    compact(value);
    value.probe = unary_probe(std::move(value.probe), true);
    value.code = "(-(" + value.code + "))";
    if (value.type == Type::boolean) value.type = Type::integer;
    const bool was_nonnegative = value.nonnegative;
    value.nonnegative = value.negative || value.truth == false;
    value.negative = was_nonnegative && value.truth == true;
    value.depth += 2;
    return value;
}

Expression Translation::logical_not(Expression value) {
    value = condition(std::move(value));
    compact(value);
    value.probe = unary_probe(std::move(value.probe), false);
    value.code = "(!(" + value.code + "))";
    if (value.truth) value.truth = !*value.truth;
    value.depth += 2;
    return value;
}

Expression Translation::factorial(Expression value, int line) {
    value = checked(std::move(value));
    if (!factorial_imported_) {
        throw TranslationError(ErrorKind::semantic, line, "factorial requiere 'from math import factorial'");
    }
    if (value.type != Type::integer) {
        throw TranslationError(ErrorKind::semantic, line, "factorial requiere un argumento entero");
    }
    if (value.negative) {
        throw TranslationError(ErrorKind::semantic, line, "factorial requiere un argumento no negativo");
    }
    compact(value);
    value.code = "factorial(" + value.code + ")";
    value.probe = {};
    value.nonnegative = true;
    value.truth = true;
    ++value.depth;
    return value;
}

Expression Translation::short_circuit(Op op, Expression left, Expression right, int line) {
    const bool conjunction = op == Op::logical_and;
    const bool stop = !conjunction;
    if (left.truth == stop) return left;
    if (left.truth) {
        const auto code = std::move(right.code);
        const auto type = right.type;
        const auto depth = right.depth;
        const auto truth = right.truth;
        const auto nonnegative = right.nonnegative;
        const auto negative = right.negative;
        gather(left, right);
        left.code = code;
        left.type = type;
        left.depth = depth;
        left.truth = truth;
        left.nonnegative = nonnegative;
        left.negative = negative;
        return left;
    }
    if (left.type != right.type) {
        throw TranslationError(ErrorKind::semantic, line, "and/or podrían producir dos tipos distintos");
    }
    if (right.truth == stop) left.truth = stop;
    left.nonnegative = left.nonnegative && right.nonnegative;
    left.negative = left.negative && right.negative;

    if (left.type == Type::boolean && right.preparation.empty()) {
        left.code = infix(left.code, spelling(op), right.code);
        left.depth = 1 + std::max(left.depth, right.depth);
        gather(left, right);
        return left;
    }

    // En Python and/or devuelven el operando elegido, con cortocircuito.
    const auto result = temporary(left.type);
    left.preparation.push_back({0, result + " = " + left.code + ";"});
    const auto test = conjunction ? result : "!(" + result + ")";
    left.preparation.push_back({0, "if (" + test + ") {"});
    gather(left, right, 1);
    left.preparation.push_back({1, result + " = " + right.code + ";"});
    left.preparation.push_back({0, "}"});
    left.code = result;
    left.depth = 0;
    return left;
}

Expression Translation::floor_divide(Expression left, Expression right) {
    gather(left, right);
    if (left.nonnegative && right.nonnegative) {
        left.code = infix(left.code, "/", right.code);
        left.depth = 1 + std::max(left.depth, right.depth);
    } else {
        const auto numerator = temporary(Type::integer);
        const auto denominator = temporary(Type::integer);
        const auto quotient = temporary(Type::integer);
        const auto integer_left = left.type == Type::boolean ? infix(left.code, "+", "0LL") : left.code;
        const auto integer_right = right.type == Type::boolean ? infix(right.code, "+", "0LL") : right.code;
        left.preparation.push_back({0, numerator + " = " + integer_left + ";"});
        left.preparation.push_back({0, denominator + " = " + integer_right + ";"});
        left.preparation.push_back({0, quotient + " = " + numerator + " / " + denominator + ";"});
        const auto mixed_sign = "((" + numerator + " < 0LL) != (" + denominator + " < 0LL))";
        const auto remainder = "((" + quotient + " * " + denominator + ") != " + numerator + ")";
        left.preparation.push_back({0, "if (" + mixed_sign + " && " + remainder + ") {"});
        left.preparation.push_back({1, quotient + " = " + quotient + " - 1LL;"});
        left.preparation.push_back({0, "}"});
        left.code = quotient;
        left.depth = 0;
    }
    left.type = Type::integer;
    left.nonnegative = left.nonnegative && right.nonnegative;
    left.negative = false;
    left.truth.reset();
    return left;
}

Expression Translation::binary(Op op, Expression left, Expression right, int line) {
    left = checked(std::move(left));
    right = checked(std::move(right));
    compact(left);
    compact(right);
    auto probe = binary_probe(op, std::move(left.probe), std::move(right.probe));
    if (op == Op::logical_and || op == Op::logical_or) {
        auto result = short_circuit(op, std::move(left), std::move(right), line);
        result.probe = std::move(probe);
        return result;
    }

    const bool real = left.type == Type::real || right.type == Type::real;
    if (op == Op::floor_divide) {
        if (real) {
            throw TranslationError(ErrorKind::semantic, line, "la división entera // requiere operandos enteros");
        }
        auto result = floor_divide(std::move(left), std::move(right));
        result.probe = std::move(probe);
        return result;
    }

    gather(left, right);
    const bool compares = comparison_op(op);
    if (compares && ((left.type == Type::integer && right.type == Type::real) ||
                     (left.type == Type::real && right.type == Type::integer))) {
        // Compara el resto de 32 bits con el double después de quitarle la
        // parte alta exacta. Así no se confunden enteros vecinos de 2^53.
        const bool integer_on_left = left.type == Type::integer;
        auto& integer_code = integer_on_left ? left.code : right.code;
        auto& real_code = integer_on_left ? right.code : left.code;
        const auto integer = temporary(Type::integer);
        const auto high = temporary(Type::integer);
        left.preparation.push_back({0, integer + " = " + integer_code + ";"});
        left.preparation.push_back({0, high + " = " + integer + " / 4294967296LL;"});
        real_code = infix(real_code, "-", infix(high, "*", "4294967296.0"));
        integer_code = infix(integer, "-", infix(high, "*", "4294967296LL"));
        left.depth = right.depth = 2 + std::max(left.depth, right.depth);
    }
    if (op == Op::divide && !real) {
        left.code = infix(left.code, "+", "0.0");
        ++left.depth;
    }
    left.code = infix(left.code, spelling(op), right.code);
    left.depth = 1 + std::max(left.depth, right.depth);
    left.nonnegative = compares || (left.nonnegative && right.nonnegative && op != Op::subtract);
    left.negative = false;
    left.truth.reset();
    left.type = compares ? Type::boolean : (real || op == Op::divide ? Type::real : Type::integer);
    left.probe = std::move(probe);
    return left;
}

Expression Translation::compare(Comparison comparison) {
    auto& operands = comparison.operands;
    const auto& operators = comparison.operators;
    if (operators.empty()) return std::move(operands.front());
    if (operators.size() == 1) {
        const int line = operands.front().line;
        return binary(operators.front(), std::move(operands[0]), std::move(operands[1]), line);
    }

    Expression result;
    result.type = Type::boolean;
    result.nonnegative = true;
    result.line = operands.front().line;
    result.code = temporary(Type::boolean);
    const auto materialize = [this, &result](Expression operand, int indent) {
        operand = checked(std::move(operand));
        Expression name;
        name.type = operand.type;
        name.code = temporary(operand.type);
        gather(result, operand, indent);
        result.preparation.push_back({indent, name.code + " = " + operand.code + ";"});
        return name;
    };
    auto previous = materialize(std::move(operands.front()), 0);
    for (std::size_t i = 0; i < operators.size(); ++i) {
        const auto indent = static_cast<int>(i);
        if (indent) result.preparation.push_back({indent - 1, "if (" + result.code + ") {"});
        auto next = materialize(std::move(operands[i + 1]), indent);
        auto check = binary(operators[i], std::move(previous), next, result.line);
        gather(result, check, indent);
        result.preparation.push_back({indent, result.code + " = " + check.code + ";"});
        previous = std::move(next);
    }
    for (std::size_t i = operators.size() - 1; i > 0; --i) {
        result.preparation.push_back({static_cast<int>(i - 1), "}"});
    }
    return result;
}

}  // namespace py2cpp
