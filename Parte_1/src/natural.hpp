#ifndef CALCULADORAS_NATURAL_HPP
#define CALCULADORAS_NATURAL_HPP

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

class Natural {
public:
    explicit Natural(std::uint32_t value = 0);

    static Natural from_binary(std::string_view digits);
    std::string to_binary() const;
    bool is_zero() const;

    // El llamador comprueba el rango antes de convertir un resultado romano.
    std::uint32_t to_uint32() const;

    friend bool operator<(const Natural& left, const Natural& right);
    friend Natural operator+(const Natural& left, const Natural& right);
    friend Natural operator-(Natural left, const Natural& right);
    friend Natural operator*(const Natural& left, const Natural& right);
    friend Natural operator/(const Natural& dividend, const Natural& divisor);

private:
    // Palabras en base 2^32, de menor a mayor peso. El cero no ocupa palabras.
    std::vector<std::uint32_t> words_;

    void trim();
    void subtract(const Natural& right);
    void append_bit(std::uint32_t bit);
};

Natural factorial(const Natural& value);

#endif
