#include "calculator.hpp"

#include <array>
#include <iostream>

namespace {
struct RomanDigit {
    int value;
    std::string_view symbol;
};

constexpr std::array<RomanDigit, 13> roman_digits{{
    {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"}, {100, "C"},
    {90, "XC"}, {50, "L"}, {40, "XL"}, {10, "X"}, {9, "IX"},
    {5, "V"}, {4, "IV"}, {1, "I"},
}};

constexpr int roman_limit = 3999;

std::string to_roman(int value) {
    std::string result;
    for (const auto& digit : roman_digits) {
        while (value >= digit.value) {
            result += digit.symbol;
            value -= digit.value;
        }
    }
    return result;
}

std::optional<Natural> read_roman(std::string_view word) {
    // El numeral canónico más largo es MMMDCCCLXXXVIII (3888).
    if (word.empty() || word.size() > 15) {
        return std::nullopt;
    }

    auto remaining = word;
    int value = 0;
    for (const auto& digit : roman_digits) {
        while (remaining.substr(0, digit.symbol.size()) == digit.symbol) {
            value += digit.value;
            remaining.remove_prefix(digit.symbol.size());
        }
    }
    if (!remaining.empty() || value > roman_limit || to_roman(value) != word) {
        return std::nullopt;
    }
    return Natural(static_cast<std::uint32_t>(value));
}
}

Calculator::Calculator(Mode mode) : mode_(mode) {}

std::optional<Natural> Calculator::read_number(std::string_view word) {
    if (mode_ == Mode::binary) {
        if (word.find_first_not_of("01") == std::string_view::npos) {
            return Natural::from_binary(word);
        }
        note_error("número binario mal formado");
        return std::nullopt;
    }

    auto value = read_roman(word);
    if (!value) {
        note_error("numeral mal formado");
    }
    return value;
}

void Calculator::note_error(std::string_view message) {
    if (pending_error_.empty()) {
        pending_error_ = message;
    }
}

void Calculator::write_error(int line_number) {
    std::cout << "error (línea " << line_number << "): " << pending_error_ << '\n';
    pending_error_.clear();
}

void Calculator::write_result(int line_number, const Natural& value) {
    if (mode_ == Mode::binary) {
        std::cout << value.to_binary() << '\n';
    } else if (value.is_zero() || Natural(roman_limit) < value) {
        note_error("resultado fuera de 1..3999");
        write_error(line_number);
    } else {
        std::cout << to_roman(static_cast<int>(value.to_uint32())) << '\n';
    }
}
