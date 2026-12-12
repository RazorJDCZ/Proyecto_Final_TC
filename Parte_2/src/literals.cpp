#include "translation.hpp"

#include <charconv>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <utility>

namespace cpp2py {
namespace {

int hex_digit(char character) {
    if (character >= '0' && character <= '9') {
        return character - '0';
    }
    if (character >= 'a' && character <= 'f') {
        return character - 'a' + 10;
    }
    if (character >= 'A' && character <= 'F') {
        return character - 'A' + 10;
    }
    return -1;
}

bool valid_utf8(std::string_view bytes) {
    std::size_t cursor = 0;
    while (cursor < bytes.size()) {
        const auto first = static_cast<unsigned char>(bytes[cursor++]);
        if (first < 0x80) {
            continue;
        }
        unsigned count;
        std::uint32_t value;
        if (first >= 0xC2 && first <= 0xDF) {
            count = 1;
            value = first & 0x1F;
        } else if (first >= 0xE0 && first <= 0xEF) {
            count = 2;
            value = first & 0x0F;
        } else if (first >= 0xF0 && first <= 0xF4) {
            count = 3;
            value = first & 0x07;
        } else {
            return false;
        }

        const std::uint32_t minimums[] = {0, 0x80, 0x800, 0x10000};
        for (unsigned i = 0; i < count; ++i) {
            if (cursor == bytes.size()) {
                return false;
            }
            const auto next = static_cast<unsigned char>(bytes[cursor++]);
            if ((next & 0xC0) != 0x80) {
                return false;
            }
            value = (value << 6) | (next & 0x3F);
        }
        if (value < minimums[count] || value > 0x10FFFF || (value >= 0xD800 && value <= 0xDFFF)) {
            return false;
        }
    }
    return true;
}

unsigned byte_escape(std::string_view text, std::size_t& index, int line) {
    const char escaped = text[index];
    constexpr std::string_view letters = "abfnrtv\\\"'?";
    constexpr std::string_view characters = "\a\b\f\n\r\t\v\\\"'?";
    if (const auto position = letters.find(escaped); position != std::string_view::npos) {
        return static_cast<unsigned char>(characters[position]);
    }

    unsigned value = 0;
    if (escaped == 'x') {
        std::size_t digits = 0;
        while (index + 1 < text.size() && hex_digit(text[index + 1]) >= 0) {
            value = value * 16 + static_cast<unsigned>(hex_digit(text[++index]));
            if (value > 255) {
                throw TranslationError(ErrorKind::lexical, line, "escape hexadecimal fuera de un byte");
            }
            ++digits;
        }
        if (digits > 0) {
            return value;
        }
    } else if (escaped >= '0' && escaped <= '7') {
        value = static_cast<unsigned>(escaped - '0');
        for (int count = 1; count < 3 && index + 1 < text.size(); ++count) {
            const char next = text[index + 1];
            if (next < '0' || next > '7') {
                break;
            }
            value = value * 8 + static_cast<unsigned>(next - '0');
            ++index;
        }
        if (value <= 255) {
            return value;
        }
    }
    throw TranslationError(ErrorKind::lexical, line, "secuencia de escape inválida o fuera del subconjunto");
}

std::string quote_python(std::string_view bytes) {
    constexpr char digits[] = "0123456789abcdef";
    std::string result = "\"";
    for (const unsigned char byte : bytes) {
        if (byte == '\\' || byte == '"') {
            result += '\\';
            result += static_cast<char>(byte);
        } else if (byte < 32 || byte == 127) {
            result += "\\x";
            result += digits[byte >> 4];
            result += digits[byte & 15];
        } else {
            result += static_cast<char>(byte);
        }
    }
    return result + '"';
}

}  // namespace

Expression integer_literal(std::string_view token, int line) {
    if (token.back() == 'L' || token.back() == 'l') {
        token.remove_suffix(2);
    }
    const int base = token.front() == '0' ? 8 : 10;
    std::int64_t value = 0;
    const auto parsed = std::from_chars(token.data(), token.data() + token.size(), value, base);
    if (parsed.ec != std::errc{} || parsed.ptr != token.data() + token.size()) {
        throw TranslationError(ErrorKind::lexical, line, "literal entero inválido o fuera de 64 bits");
    }
    Expression result;
    result.type = Type::integer;
    result.code = std::to_string(value);
    result.nonnegative = true;
    result.truth = value != 0;
    return result;
}

Expression real_literal(std::string token, int line) {
    char* end = nullptr;
    const auto value = std::strtod(token.c_str(), &end);
    if (end != token.data() + token.size() || !std::isfinite(value)) {
        throw TranslationError(ErrorKind::lexical, line, "literal double inválido o fuera de rango");
    }

    if (token.front() == '.') {
        token.insert(0, "0");
    }
    auto exponent = token.find_first_of("Ee");
    if (exponent == std::string::npos) {
        exponent = token.size();
    }
    if (token[exponent - 1] == '.') {
        token.insert(exponent, "0");
    }
    Expression result;
    result.type = Type::real;
    result.code = std::move(token);
    result.nonnegative = true;
    result.truth = value != 0;
    return result;
}

Expression boolean_literal(bool value) {
    Expression result;
    result.type = Type::boolean;
    result.code = value ? "True" : "False";
    result.nonnegative = true;
    result.truth = value;
    return result;
}

Expression string_literal(std::string_view token, int line) {
    const auto text = token.substr(1, token.size() - 2);
    std::string bytes;
    for (std::size_t index = 0; index < text.size(); ++index) {
        const auto character = text[index];
        if (character == '\\') {
            ++index;
            bytes += static_cast<char>(byte_escape(text, index, line));
        } else {
            bytes += character;
        }
    }
    // cout trata un literal como cadena terminada por el primer byte nulo.
    if (const auto end = bytes.find('\0'); end != std::string::npos) {
        bytes.resize(end);
    }
    if (!valid_utf8(bytes)) {
        throw TranslationError(ErrorKind::lexical, line, "la cadena de salida debe representar texto UTF-8");
    }
    Expression result;
    result.type = Type::text;
    result.code = quote_python(bytes);
    return result;
}

}  // namespace cpp2py
