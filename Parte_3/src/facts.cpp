#include "translation.hpp"

#include <cmath>
#include <limits>
#include <utility>

namespace py2cpp {
namespace {

bool truth(const Constant& value) {
    return std::visit([](auto item) { return item != 0; }, value);
}

std::int64_t integer(const Constant& value) {
    if (const auto boolean = std::get_if<bool>(&value)) return *boolean;
    return std::get<std::int64_t>(value);
}

double real(const Constant& value) {
    return std::visit([](auto item) { return static_cast<double>(item); }, value);
}

template <class Number>
std::optional<Constant> comparison(Op op, Number left, Number right) {
    switch (op) {
        case Op::less: return left < right;
        case Op::less_equal: return left <= right;
        case Op::greater: return left > right;
        case Op::greater_equal: return left >= right;
        case Op::equal: return left == right;
        case Op::not_equal: return left != right;
        default: return std::nullopt;
    }
}

std::optional<Constant> apply(Op op, const Constant& left, const Constant& right) {
    const bool left_real = std::holds_alternative<double>(left);
    const bool right_real = std::holds_alternative<double>(right);
    if (op == Op::logical_and || op == Op::logical_or) return right;
    if (op == Op::less || op == Op::less_equal || op == Op::greater || op == Op::greater_equal ||
        op == Op::equal || op == Op::not_equal) {
        if (!left_real && !right_real) return comparison(op, integer(left), integer(right));
        if (left_real == right_real) return comparison(op, real(left), real(right));
        constexpr std::int64_t exact = 1LL << 53;
        const auto integral = integer(left_real ? right : left);
        if (integral < -exact || integral > exact) return std::nullopt;
        return comparison(op, real(left), real(right));
    }

    if (left_real || right_real || op == Op::divide) {
        if (!left_real && !right_real &&
            (std::abs(real(left)) >= 9007199254740992.0 || std::abs(real(right)) >= 9007199254740992.0)) {
            return std::nullopt;
        }
        const auto a = real(left);
        const auto b = real(right);
        double result = 0;
        switch (op) {
            case Op::add: result = a + b; break;
            case Op::subtract: result = a - b; break;
            case Op::multiply: result = a * b; break;
            case Op::divide:
                if (b == 0) return std::nullopt;
                result = a / b;
                break;
            default: return std::nullopt;
        }
        if (std::isfinite(result)) return result;
        return std::nullopt;
    }

    const auto a = integer(left);
    const auto b = integer(right);
    // La propagación es opcional. Con este límite no desborda al multiplicar.
    constexpr std::int64_t limit = 1LL << 30;
    if (a < -limit || a > limit || b < -limit || b > limit) return std::nullopt;
    switch (op) {
        case Op::add: return a + b;
        case Op::subtract: return a - b;
        case Op::multiply: return a * b;
        case Op::floor_divide:
            if (b == 0) return std::nullopt;
            return a / b - ((a < 0) != (b < 0) && a % b != 0 ? 1 : 0);
        default: return std::nullopt;
    }
}

}  // namespace

Probe constant(Constant value) {
    return [value = std::move(value)](const Facts&) { return std::optional<Constant>(value); };
}

Probe unary_probe(Probe operand, bool negate) {
    if (!operand) return {};
    return [operand = std::move(operand), negate](const Facts& facts) -> std::optional<Constant> {
        const auto value = operand(facts);
        if (!value) return std::nullopt;
        if (!negate) return !truth(*value);
        if (const auto number = std::get_if<double>(&*value)) return -*number;
        const auto number = integer(*value);
        if (number == std::numeric_limits<std::int64_t>::min()) return std::nullopt;
        return -number;
    };
}

Probe binary_probe(Op op, Probe left, Probe right) {
    if (!left || !right) return {};
    return [op, left = std::move(left), right = std::move(right)](const Facts& facts) -> std::optional<Constant> {
        const auto a = left(facts);
        if (!a) return std::nullopt;
        if ((op == Op::logical_and && !truth(*a)) || (op == Op::logical_or && truth(*a))) return a;
        const auto b = right(facts);
        return b ? apply(op, *a, *b) : std::nullopt;
    };
}

std::optional<bool> known_truth(const Expression& expression, const Facts& facts) {
    if (expression.truth) return expression.truth;
    if (expression.probe) {
        if (const auto value = expression.probe(facts)) return truth(*value);
    }
    return std::nullopt;
}

}  // namespace py2cpp
