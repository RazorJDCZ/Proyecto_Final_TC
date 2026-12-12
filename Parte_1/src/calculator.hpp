#ifndef CALCULADORAS_CALCULATOR_HPP
#define CALCULADORAS_CALCULATOR_HPP

#include "natural.hpp"

#include <optional>
#include <string>
#include <string_view>

enum class Mode { binary, roman };

class Calculator {
public:
    explicit Calculator(Mode mode);

    std::optional<Natural> read_number(std::string_view word);
    void note_error(std::string_view message);
    void write_error(int line);
    void write_result(int line, const Natural& value);

    int line = 1;
    bool line_has_input = false;

private:
    Mode mode_;
    std::string pending_error_;
};

#endif
