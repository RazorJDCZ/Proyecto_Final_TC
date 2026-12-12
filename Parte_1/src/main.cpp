#include "parser.hpp"

int main() {
#ifdef CALC_ROMAN
    Calculator calculator(Mode::roman);
#else
    Calculator calculator(Mode::binary);
#endif
    calc::Parser parser(calculator);
    return parser.parse();
}
