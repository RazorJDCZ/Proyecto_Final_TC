#include "parser.hpp"

#include <iostream>

int main() {
    try {
        cpp2py::Translation translation;
        cpp2py::Parser parser(translation);
        if (parser.parse() != 0) {
            return 1;
        }
        std::cout << translation.render();
        return std::cout ? 0 : 2;
    } catch (const cpp2py::TranslationError& error) {
        std::cout << "error " << cpp2py::error_label(error.kind)
                  << " (línea " << error.source_line << "): " << error.what() << '\n';
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Error de ejecución: " << error.what() << '\n';
        return 2;
    }
}
