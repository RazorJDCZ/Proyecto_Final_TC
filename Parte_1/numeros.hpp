// Números naturales de tamaño arbitrario para las calculadoras.
//
// Un número se guarda como una cadena de bits sin ceros a la izquierda
// ("0", "1", "101", ...). Así los resultados intermedios pueden crecer
// sin límite (por ejemplo 10101! = 21!, que no cabe en 64 bits) y la
// calculadora binaria imprime el número tal como está guardado.
// Las operaciones son los algoritmos de primaria, pero en base 2.
#ifndef NUMEROS_HPP
#define NUMEROS_HPP

#include <string>

typedef std::string Numero;

// Quita los ceros a la izquierda; el cero queda como "0".
inline Numero normalizar(const Numero& a) {
    size_t i = a.find('1');
    return i == std::string::npos ? "0" : a.substr(i);
}

inline bool es_cero(const Numero& a) { return a == "0"; }

// a < b: el más corto es menor; con igual longitud se comparan como texto.
inline bool menor(const Numero& a, const Numero& b) {
    if (a.size() != b.size()) return a.size() < b.size();
    return a < b;
}

inline Numero sumar(const Numero& a, const Numero& b) {
    Numero r;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, acarreo = 0;
    while (i >= 0 || j >= 0 || acarreo) {
        int s = acarreo;
        if (i >= 0) s += a[i--] - '0';
        if (j >= 0) s += b[j--] - '0';
        r.insert(r.begin(), char('0' + s % 2));
        acarreo = s / 2;
    }
    return normalizar(r);
}

// Requiere a >= b (el parser lo comprueba antes).
inline Numero restar(const Numero& a, const Numero& b) {
    Numero r;
    int i = (int)a.size() - 1, j = (int)b.size() - 1, prestamo = 0;
    while (i >= 0) {
        int d = (a[i--] - '0') - prestamo - (j >= 0 ? b[j--] - '0' : 0);
        prestamo = d < 0;
        r.insert(r.begin(), char('0' + (d + 2) % 2));
    }
    return normalizar(r);
}

// Desplazar y sumar: por cada bit de b se corre r un lugar y, si el bit es 1, se suma a.
inline Numero multiplicar(const Numero& a, const Numero& b) {
    Numero r = "0";
    for (char bit : b) {
        r = normalizar(r + "0");
        if (bit == '1') r = sumar(r, a);
    }
    return r;
}

// División larga entera (descarta el resto). Requiere b distinto de cero.
inline Numero dividir(const Numero& a, const Numero& b) {
    Numero cociente, resto = "0";
    for (char bit : a) {
        resto = normalizar(resto + bit);
        if (menor(resto, b)) {
            cociente += '0';
        } else {
            resto = restar(resto, b);
            cociente += '1';
        }
    }
    return normalizar(cociente);
}

inline Numero factorial(const Numero& n) {
    Numero r = "1";
    for (Numero i = "1"; !menor(n, i); i = sumar(i, "1")) r = multiplicar(r, i);
    return r;
}

// Conversión con enteros pequeños (solo para los numerales romanos).
inline Numero desde_entero(long v) {
    Numero r;
    do { r.insert(r.begin(), char('0' + v % 2)); v /= 2; } while (v > 0);
    return r;
}

inline long a_entero(const Numero& a) {  // solo se llama con valores <= 3999
    long v = 0;
    for (char bit : a) v = v * 2 + (bit - '0');
    return v;
}

// --- Numerales romanos ---------------------------------------------------

inline int valor_simbolo(char c) {
    switch (c) {
        case 'I': return 1;    case 'V': return 5;    case 'X': return 10;
        case 'L': return 50;   case 'C': return 100;  case 'D': return 500;
        default:  return 1000; // 'M'
    }
}

// El lexer ya validó el numeral con la expresión regular, así que basta la
// regla de siempre: un símbolo menor que el siguiente se resta.
inline long romano_a_entero(const std::string& s) {
    long total = 0;
    for (size_t i = 0; i < s.size(); i++) {
        int v = valor_simbolo(s[i]);
        if (i + 1 < s.size() && v < valor_simbolo(s[i + 1])) total -= v;
        else total += v;
    }
    return total;
}

inline std::string entero_a_romano(long v) {
    const long valores[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
    const char* simbolos[] = {"M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I"};
    std::string r;
    for (int i = 0; i < 13; i++) {
        while (v >= valores[i]) { r += simbolos[i]; v -= valores[i]; }
    }
    return r;
}

#endif
