#include "parser.hpp"

#include <iostream>

int main() {
    try {
        py2cpp::Translation translation;
        py2cpp::Layout layout;
        py2cpp::Parser parser(translation, layout);
        if (parser.parse() != 0) return 1;
        std::cout << translation.render();
        return std::cout ? 0 : 2;
    } catch (const py2cpp::TranslationError& error) {
        std::cout << "error " << py2cpp::error_label(error.kind)
                  << " (línea " << error.line << "): " << error.what() << '\n';
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Error de ejecución: " << error.what() << '\n';
        return 2;
    }
}
