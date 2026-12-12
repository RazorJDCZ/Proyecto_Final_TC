#include "natural.hpp"

#include <algorithm>
#include <cstddef>

namespace {
constexpr unsigned word_bits = 32;
}

Natural::Natural(std::uint32_t value) {
    if (value != 0) {
        words_.push_back(value);
    }
}

Natural Natural::from_binary(std::string_view digits) {
    Natural result;
    while (!digits.empty()) {
        const auto count = std::min<std::size_t>(digits.size(), word_bits);
        std::uint32_t word = 0;
        for (const char digit : digits.substr(digits.size() - count)) {
            word = (word << 1) | static_cast<std::uint32_t>(digit - '0');
        }
        result.words_.push_back(word);
        digits.remove_suffix(count);
    }
    result.trim();
    return result;
}

std::string Natural::to_binary() const {
    if (is_zero()) {
        return "0";
    }

    std::string digits;
    digits.reserve(words_.size() * word_bits);
    for (auto word = words_.rbegin(); word != words_.rend(); ++word) {
        for (int bit = word_bits - 1; bit >= 0; --bit) {
            const char digit = ((*word >> bit) & 1u) ? '1' : '0';
            if (digit == '1' || !digits.empty()) {
                digits.push_back(digit);
            }
        }
    }
    return digits;
}

bool Natural::is_zero() const {
    return words_.empty();
}

std::uint32_t Natural::to_uint32() const {
    return is_zero() ? 0 : words_.front();
}

void Natural::trim() {
    while (!words_.empty() && words_.back() == 0) {
        words_.pop_back();
    }
}

bool operator<(const Natural& left, const Natural& right) {
    if (left.words_.size() != right.words_.size()) {
        return left.words_.size() < right.words_.size();
    }
    return std::lexicographical_compare(
        left.words_.rbegin(), left.words_.rend(),
        right.words_.rbegin(), right.words_.rend());
}

Natural operator+(const Natural& left, const Natural& right) {
    Natural result;
    const auto count = std::max(left.words_.size(), right.words_.size());
    result.words_.reserve(count + 1);
    std::uint64_t carry = 0;
    for (std::size_t i = 0; i < count; ++i) {
        const auto a = i < left.words_.size() ? left.words_[i] : 0;
        const auto b = i < right.words_.size() ? right.words_[i] : 0;
        const auto sum = carry + a + b;
        result.words_.push_back(static_cast<std::uint32_t>(sum));
        carry = sum >> word_bits;
    }
    if (carry != 0) {
        result.words_.push_back(static_cast<std::uint32_t>(carry));
    }
    return result;
}

void Natural::subtract(const Natural& right) {
    // Precondición: *this >= right. El préstamo se propaga hacia la izquierda.
    constexpr std::uint64_t base = std::uint64_t{1} << word_bits;
    std::uint64_t borrow = 0;
    for (std::size_t i = 0; i < right.words_.size() || borrow != 0; ++i) {
        const std::uint64_t a = words_[i];
        const auto b = borrow + (i < right.words_.size() ? right.words_[i] : 0);
        borrow = a < b;
        words_[i] = static_cast<std::uint32_t>(a + borrow * base - b);
    }
    trim();
}

Natural operator-(Natural left, const Natural& right) {
    left.subtract(right);
    return left;
}

Natural operator*(const Natural& left, const Natural& right) {
    Natural result;
    if (left.is_zero() || right.is_zero()) {
        return result;
    }

    result.words_.resize(left.words_.size() + right.words_.size());
    for (std::size_t i = 0; i < left.words_.size(); ++i) {
        std::uint64_t carry = 0;
        for (std::size_t j = 0; j < right.words_.size(); ++j) {
            const auto product = std::uint64_t{left.words_[i]} * right.words_[j]
                                 + result.words_[i + j] + carry;
            result.words_[i + j] = static_cast<std::uint32_t>(product);
            carry = product >> word_bits;
        }
        result.words_[i + right.words_.size()] = static_cast<std::uint32_t>(carry);
    }
    result.trim();
    return result;
}

void Natural::append_bit(std::uint32_t bit) {
    for (auto& word : words_) {
        const auto next_bit = word >> (word_bits - 1);
        word = (word << 1) | bit;
        bit = next_bit;
    }
    if (bit != 0) {
        words_.push_back(bit);
    }
}

Natural operator/(const Natural& dividend, const Natural& divisor) {
    // El parser rechaza un divisor cero antes de llegar a este operador.
    Natural quotient;
    if (dividend < divisor) {
        return quotient;
    }

    quotient.words_.resize(dividend.words_.size());
    if (divisor.words_.size() == 1) {
        std::uint64_t remainder = 0;
        const auto denominator = divisor.words_.front();
        for (std::size_t i = dividend.words_.size(); i-- > 0;) {
            const auto partial = (remainder << word_bits) | dividend.words_[i];
            quotient.words_[i] = static_cast<std::uint32_t>(partial / denominator);
            remainder = partial % denominator;
        }
    } else {
        // División larga binaria: bajar un bit, comparar y restar el divisor si cabe.
        Natural remainder;
        for (std::size_t i = dividend.words_.size(); i-- > 0;) {
            for (int bit = word_bits - 1; bit >= 0; --bit) {
                remainder.append_bit((dividend.words_[i] >> bit) & 1u);
                if (!(remainder < divisor)) {
                    remainder.subtract(divisor);
                    quotient.words_[i] |= std::uint32_t{1} << bit;
                }
            }
        }
    }
    quotient.trim();
    return quotient;
}

Natural factorial(const Natural& value) {
    const Natural one(1);
    Natural result(1);
    for (Natural factor(2); !(value < factor); factor = factor + one) {
        result = factor * result;
    }
    return result;
}
