#include "translation.hpp"

#include <algorithm>
#include <iterator>
#include <utility>

namespace cpp2py {
namespace {

const char* binary_spelling(Binary op) {
    switch (op) {
        case Binary::add: return "+";
        case Binary::subtract: return "-";
        case Binary::multiply: return "*";
        case Binary::divide: return "/";
        case Binary::less: return "<";
        case Binary::less_equal: return "<=";
        case Binary::greater: return ">";
        case Binary::greater_equal: return ">=";
        case Binary::equal: return "==";
        case Binary::not_equal: return "!=";
        case Binary::logical_and: return "and";
        case Binary::logical_or: return "or";
    }
    throw std::logic_error("operador desconocido");
}

bool is_comparison(Binary op) {
    switch (op) {
        case Binary::less: case Binary::less_equal: case Binary::greater:
        case Binary::greater_equal: case Binary::equal: case Binary::not_equal:
            return true;
        default:
            return false;
    }
}

std::string infix(const std::string& left, std::string_view symbol, const std::string& right) {
    return "(" + left + " " + std::string(symbol) + " " + right + ")";
}

void promote_real(Expression& value) {
    if (value.type != Type::real) {
        value.code = infix(value.code, "+", "0.0");
        value.type = Type::real;
        ++value.depth;
    }
}

void add_reads(Expression& destination, Expression& source) {
    std::move(source.reads.begin(), source.reads.end(), std::back_inserter(destination.reads));
}

}  // namespace

void append_code(PythonCode& destination, PythonCode source, int indent) {
    for (auto& line : source) {
        line.indent += indent;
        destination.push_back(std::move(line));
    }
}

Expression condition(Expression value) {
    if (value.type != Type::boolean) {
        value.code = infix(value.code, "!=", "0");
        value.type = Type::boolean;
        value.nonnegative = true;
        ++value.depth;
    }
    return value;
}

void Translation::compact(Expression& value) {
    // Reduce el anidamiento de paréntesis para expresiones muy largas.
    if (value.depth >= 40) {
        const auto name = temporary();
        value.preparation.push_back({0, name + " = " + value.code});
        value.code = name;
        value.depth = 0;
    }
}

Expression Translation::negate(Expression value) {
    compact(value);
    value.code = "(-" + value.code + ")";
    if (value.type == Type::boolean) {
        value.type = Type::integer;
    }
    value.nonnegative = value.truth == false;
    ++value.depth;
    return value;
}

Expression Translation::logical_not(Expression value) {
    value = condition(std::move(value));
    compact(value);
    value.code = "(not " + value.code + ")";
    if (value.truth) {
        value.truth = !*value.truth;
    }
    ++value.depth;
    return value;
}

Expression Translation::short_circuit(Binary op, Expression left, Expression right) {
    left = condition(std::move(left));
    right = condition(std::move(right));
    const bool conjunction = op == Binary::logical_and;
    const bool stop_value = !conjunction;
    if (left.truth == stop_value) {
        return left;
    }
    add_reads(left, right);
    if (right.truth == stop_value) {
        left.truth = stop_value;
    } else if (left.truth) {
        left.truth = right.truth;
    }

    if (right.preparation.empty()) {
        left.code = infix(left.code, binary_spelling(op), right.code);
        left.depth = 1 + std::max(left.depth, right.depth);
        return left;
    }

    // Las preparaciones de la derecha son perezosas igual que && y ||.
    const auto result = temporary();
    left.preparation.push_back({0, result + " = " + left.code});
    left.preparation.push_back({0, conjunction ? "if " + result + ":" : "if not " + result + ":"});
    append_code(left.preparation, std::move(right.preparation), 1);
    left.preparation.push_back({1, result + " = " + right.code});
    left.code = result;
    left.depth = 0;
    return left;
}

Expression Translation::binary(Binary op, Expression left, Expression right) {
    compact(left);
    compact(right);
    if (op == Binary::logical_and || op == Binary::logical_or) {
        return short_circuit(op, std::move(left), std::move(right));
    }

    const bool real = left.type == Type::real || right.type == Type::real;
    if (real) {
        promote_real(left);
        promote_real(right);
    }
    add_reads(left, right);
    append_code(left.preparation, std::move(right.preparation));
    const bool nonnegative = left.nonnegative && right.nonnegative;
    std::string_view symbol = binary_spelling(op);
    if (op == Binary::divide && !real) {
        symbol = "//";
        if (!nonnegative) {
            // Ajusta el numerador solo si el cociente es negativo. El ajuste
            // se mantiene dentro del rango aunque un operando sea INT64_MIN.
            const auto numerator = temporary();
            const auto denominator = temporary();
            left.preparation.push_back({0, numerator + " = (" + left.code + " + 0)"});
            left.preparation.push_back({0, denominator + " = (" + right.code + " + 0)"});
            left.preparation.push_back({0, "if (" + numerator + " < 0) and (" + denominator + " > 0):"});
            left.preparation.push_back({1, numerator + " = (" + numerator + " + (" + denominator + " - 1))"});
            left.preparation.push_back({0, "elif (" + numerator + " > 0) and (" + denominator + " < 0):"});
            left.preparation.push_back({1, numerator + " = (" + numerator + " + (" + denominator + " + 1))"});
            left.code = numerator;
            right.code = denominator;
            left.depth = right.depth = 0;
        }
    }

    left.code = infix(left.code, symbol, right.code);
    left.depth = 1 + std::max(left.depth, right.depth);
    left.truth.reset();
    if (is_comparison(op)) {
        left.type = Type::boolean;
        left.nonnegative = true;
    } else {
        left.type = real ? Type::real : Type::integer;
        left.nonnegative = nonnegative && op != Binary::subtract;
    }
    return left;
}

Expression Translation::factorial(Expression value, int source_line) {
    if (value.type != Type::integer) {
        throw TranslationError(ErrorKind::semantic, source_line, "factorial requiere un argumento entero");
    }
    compact(value);
    if (!value.nonnegative) {
        // factorial.h devuelve 1 para argumentos negativos, igual que para 0.
        const auto argument = temporary();
        value.preparation.push_back({0, argument + " = " + value.code});
        value.preparation.push_back({0, "if (" + argument + " < 0):"});
        value.preparation.push_back({1, argument + " = 0"});
        value.code = argument;
        value.depth = 0;
    }
    value.code = "factorial(" + value.code + ")";
    ++value.depth;
    value.nonnegative = true;
    value.truth = true;
    uses_factorial_ = true;
    return value;
}

Statement Translation::store(Statement::Kind kind, SymbolId target, Expression value, int source_line) {
    const auto& symbol = symbols_[target];
    if (symbol.type == Type::real && value.type == Type::integer) {
        promote_real(value);
    }
    if (symbol.type != value.type) {
        throw TranslationError(ErrorKind::semantic, source_line,
                               "tipo incompatible para '" + symbol.original + "'");
    }
    return {kind, std::move(value), target, {}, {}};
}

}  // namespace cpp2py
