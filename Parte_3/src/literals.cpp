#include "translation.hpp"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <utility>

namespace py2cpp {
namespace {

std::string without_separators(std::string_view source) {
    std::string clean(source);
    clean.erase(std::remove(clean.begin(), clean.end(), '_'), clean.end());
    return clean;
}

int hex_digit(char character) {
    if (character >= '0' && character <= '9') return character - '0';
    if (character >= 'a' && character <= 'f') return character - 'a' + 10;
    if (character >= 'A' && character <= 'F') return character - 'A' + 10;
    return -1;
}

std::uint32_t escape_value(std::string_view text, std::size_t& index, int line) {
    const auto escaped = text[index];
    constexpr std::string_view basic = "abfnrtv\\\"'";
    constexpr std::string_view values = "\a\b\f\n\r\t\v\\\"'";
    if (const auto where = basic.find(escaped); where != std::string_view::npos) {
        return static_cast<unsigned char>(values[where]);
    }

    std::uint32_t result = 0;
    if (escaped >= '0' && escaped <= '7') {
        result = static_cast<std::uint32_t>(escaped - '0');
        for (int count = 1; count < 3 && index + 1 < text.size(); ++count) {
            const auto next = text[index + 1];
            if (next < '0' || next > '7') break;
            result = result * 8 + static_cast<std::uint32_t>(next - '0');
            ++index;
        }
        return result;
    }
    const int digits = escaped == 'x' ? 2 : escaped == 'u' ? 4 : escaped == 'U' ? 8 : 0;
    if (digits > 0 && index + digits < text.size()) {
        for (int i = 0; i < digits; ++i) {
            const auto digit = hex_digit(text[++index]);
            if (digit < 0) {
                throw TranslationError(ErrorKind::lexical, line, "escape hexadecimal incompleto");
            }
            result = (result << 4) | static_cast<std::uint32_t>(digit);
        }
        return result;
    }
    throw TranslationError(ErrorKind::lexical, line, "secuencia de escape inválida o fuera del subconjunto");
}

void append_utf8(std::string& text, std::uint32_t value, int line) {
    if (value == 0 || value > 0x10FFFF || (value >= 0xD800 && value <= 0xDFFF)) {
        throw TranslationError(ErrorKind::lexical, line, "la cadena debe ser texto Unicode sin bytes nulos");
    }
    const auto continuation = [&text](std::uint32_t bits) {
        text += static_cast<char>(0x80 | (bits & 63));
    };
    if (value < 0x80) {
        text += static_cast<char>(value);
    } else if (value < 0x800) {
        text += static_cast<char>(0xC0 | (value >> 6));
        continuation(value);
    } else if (value < 0x10000) {
        text += static_cast<char>(0xE0 | (value >> 12));
        continuation(value >> 6);
        continuation(value);
    } else {
        text += static_cast<char>(0xF0 | (value >> 18));
        continuation(value >> 12);
        continuation(value >> 6);
        continuation(value);
    }
}

std::string quote_cpp(std::string_view text) {
    std::string quoted = "\"";
    for (const unsigned char byte : text) {
        if (byte == '\\' || byte == '"') {
            quoted += '\\';
            quoted += static_cast<char>(byte);
        } else if (byte < 32 || byte == 127) {
            // Tres dígitos octales preservan el byte aunque siga un número.
            quoted += '\\';
            quoted += static_cast<char>('0' + (byte >> 6));
            quoted += static_cast<char>('0' + ((byte >> 3) & 7));
            quoted += static_cast<char>('0' + (byte & 7));
        } else {
            quoted += static_cast<char>(byte);
        }
    }
    return quoted + '"';
}

}  // namespace

Expression parse_integer(std::string_view token, int line) {
    const auto clean = without_separators(token);
    std::string_view digits(clean);
    int base = 10;
    if (digits.size() > 2 && digits.front() == '0') {
        switch (digits[1]) {
            case 'b': case 'B': base = 2; break;
            case 'o': case 'O': base = 8; break;
            case 'x': case 'X': base = 16; break;
            default: break;
        }
        if (base != 10) digits.remove_prefix(2);
    }

    constexpr std::uint64_t maximum = std::numeric_limits<std::int64_t>::max();
    std::uint64_t value = 0;
    const auto parsed = std::from_chars(digits.data(), digits.data() + digits.size(), value, base);
    if (parsed.ec != std::errc{} || parsed.ptr != digits.data() + digits.size() || value > maximum + 1) {
        throw TranslationError(ErrorKind::lexical, line, "literal entero inválido o fuera de 64 bits");
    }
    Expression result;
    result.code = std::to_string(value) + "LL";
    result.truth = value != 0;
    result.nonnegative = true;
    result.minimum_magnitude = value == maximum + 1;
    if (!result.minimum_magnitude) result.probe = constant(static_cast<std::int64_t>(value));
    result.line = line;
    return result;
}

Expression parse_real(std::string token, int line) {
    token = without_separators(token);
    char* end = nullptr;
    const auto value = std::strtod(token.c_str(), &end);
    if (end != token.data() + token.size() || !std::isfinite(value)) {
        throw TranslationError(ErrorKind::lexical, line, "literal float fuera de rango");
    }
    if (token.front() == '.') token.insert(0, "0");
    auto exponent = token.find_first_of("Ee");
    if (exponent == std::string::npos) exponent = token.size();
    if (token[exponent - 1] == '.') token.insert(exponent, "0");
    Expression result;
    result.type = Type::real;
    result.truth = value != 0;
    result.probe = constant(value);
    result.nonnegative = true;
    result.code = std::move(token);
    result.line = line;
    return result;
}

Expression parse_boolean(bool value, int line) {
    Expression result;
    result.type = Type::boolean;
    result.code = value ? "true" : "false";
    result.truth = value;
    result.probe = constant(value);
    result.nonnegative = true;
    result.line = line;
    return result;
}

Expression parse_string(std::string_view token, int line) {
    const auto contents = token.substr(1, token.size() - 2);
    std::string text;
    for (std::size_t i = 0; i < contents.size(); ++i) {
        if (contents[i] == '\\') {
            ++i;
            append_utf8(text, escape_value(contents, i, line), line);
        } else {
            if (contents[i] == '\0') {
                throw TranslationError(ErrorKind::lexical, line, "byte nulo en la cadena");
            }
            text += contents[i];
        }
    }
    Expression result;
    result.type = Type::text;
    result.code = quote_cpp(text);
    result.line = line;
    return result;
}

}  // namespace py2cpp
