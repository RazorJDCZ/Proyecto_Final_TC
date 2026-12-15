// Piezas comunes a los dos traductores (cpp2py y py2cpp).
//
// La idea central: cada expresión se traduce de abajo hacia arriba y su valor
// semántico ($$) guarda tres cosas:
//   - el código ya traducido al lenguaje destino,
//   - su tipo (para decidir cómo traducir la división, la impresión, etc.),
//   - su precedencia en el lenguaje destino (para saber cuándo hacen falta paréntesis).
#ifndef TRADUCTOR_HPP
#define TRADUCTOR_HPP

#include <cstdlib>
#include <iostream>
#include <string>

enum Tipo { ENTERO, REAL, BOOLEANO, CADENA };

inline const char* nombre_tipo(Tipo t) {
    switch (t) {
        case ENTERO:   return "entero";
        case REAL:     return "real";
        case BOOLEANO: return "booleano";
        default:       return "cadena";
    }
}

// Precedencia de algo que nunca necesita paréntesis: literales, variables y llamadas.
const int ATOMO = 100;

struct Expr {
    std::string codigo;
    Tipo tipo;
    int prec;
    bool no_negativo;   // se sabe que su valor es >= 0 (literales, factorial, ...)
};

inline Expr* nueva_expr(const std::string& codigo, Tipo tipo, int prec, bool no_negativo = false) {
    return new Expr{codigo, tipo, prec, no_negativo};
}

// Código de e, entre paréntesis si su precedencia es menor que la mínima pedida.
inline std::string parentesis(const Expr* e, int minima) {
    return e->prec >= minima ? e->codigo : "(" + e->codigo + ")";
}

// Una sentencia traducida. es_if sirve en cpp2py para convertir "else if" en "elif".
struct Sent {
    std::string codigo;   // una o más líneas, cada una terminada en '\n'
    bool es_if;
};

inline Sent* nueva_sent(const std::string& codigo, bool es_if = false) {
    return new Sent{codigo, es_if};
}

// Agrega un nivel de sangría (4 espacios) a cada línea del código.
inline std::string indentar(const std::string& codigo) {
    std::string r;
    bool inicio = true;
    for (char c : codigo) {
        if (inicio && c != '\n') r += "    ";
        r += c;
        inicio = (c == '\n');
    }
    return r;
}

// Los errores léxicos, sintácticos y semánticos detienen la traducción: se
// imprime el mensaje en lugar del programa traducido.
[[noreturn]] inline void error(const char* clase, int linea, const std::string& mensaje) {
    std::cout << "error " << clase << " en línea " << linea << ": " << mensaje << std::endl;
    std::exit(1);
}

#endif
