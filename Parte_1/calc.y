/* Gramática de las calculadoras binaria y romana.
 *
 * El mismo parser sirve para las dos: solo cambian el lexer (qué es un NUMERO)
 * y la forma de imprimir el resultado. Cada línea se evalúa al reducirla; si hay
 * un error, la regla "error FIN_LINEA" descarta el resto de la línea y se sigue
 * con la siguiente.
 */
%{
#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <utility>
#include "numeros.hpp"

int yylex();
void yyerror(const char*);
void iniciar_lexer(bool romano);

static bool modo_romano;
static bool mostrar_arbol;
static std::ofstream archivo_arbol;
static int numero_linea = 1;
static std::string error_pendiente;   /* primer error encontrado en la línea */

using Rama = std::unique_ptr<struct NodoDerivacion>;

struct NodoDerivacion {
    std::string simbolo;
    std::array<Rama, 3> hijos;
};

struct Expresion {
    Numero valor;
    Rama arbol;  /* Se construye solo cuando se activa ARBOL. */
};

static Rama hoja(std::string simbolo) {
    return std::make_unique<NodoDerivacion>(NodoDerivacion{std::move(simbolo), {}});
}

/* Las producciones de expr tienen entre uno y tres símbolos. */
static Rama derivar(Rama primero, Rama segundo = {}, Rama tercero = {}) {
    return std::make_unique<NodoDerivacion>(
        NodoDerivacion{"expr", {std::move(primero), std::move(segundo), std::move(tercero)}});
}

Expresion* crear_literal(Numero valor, const char* lexema) {
    Rama arbol;
    if (mostrar_arbol) {
        arbol = derivar(hoja(std::string("NUMERO ") + lexema));
    }
    return new Expresion{std::move(valor), std::move(arbol)};
}

static Expresion* combinar(Expresion* izquierda, char operador, Expresion* derecha, Numero valor) {
    std::unique_ptr<Expresion> operando_derecho(derecha);
    izquierda->valor = std::move(valor);
    if (mostrar_arbol) {
        izquierda->arbol = derivar(std::move(izquierda->arbol), hoja(std::string(1, operador)),
                                   std::move(operando_derecho->arbol));
    }
    return izquierda;
}

static void escribir_ramas(std::ostream& salida, const NodoDerivacion& nodo, const std::string& prefijo) {
    for (std::size_t i = 0; i < nodo.hijos.size() && nodo.hijos[i]; ++i) {
        const bool ultimo = i + 1 == nodo.hijos.size() || !nodo.hijos[i + 1];
        const auto& hijo = *nodo.hijos[i];
        salida << prefijo << (ultimo ? "└── " : "├── ") << hijo.simbolo << '\n';
        escribir_ramas(salida, hijo, prefijo + (ultimo ? "    " : "│   "));
    }
}

/* Guarda el primer error de la línea (los siguientes son consecuencia de ese). */
void anotar_error(const std::string& mensaje) {
    if (error_pendiente.empty()) error_pendiente = mensaje;
}

static void imprimir_error() {
    std::cout << "error en línea " << numero_linea << ": " << error_pendiente << "\n";
    error_pendiente.clear();
}

static void imprimir_resultado(const Expresion& expresion) {
    const Numero& n = expresion.valor;
    if (!modo_romano) {
        std::cout << n << "\n";
    } else if (es_cero(n) || menor(desde_entero(3999), n)) {
        anotar_error("resultado fuera de 1..3999");
        imprimir_error();
        return;
    } else {
        std::cout << entero_a_romano(a_entero(n)) << "\n";
    }
    if (expresion.arbol) {
        archivo_arbol << "Árbol de derivación de la línea " << numero_linea << '\n';
        archivo_arbol << expresion.arbol->simbolo << '\n';
        escribir_ramas(archivo_arbol, *expresion.arbol, "");
        archivo_arbol << '\n';
    }
}
%}

%code requires {
    struct Expresion;
}

%define parse.trace

%union {
    Expresion* expresion;
}

%token <expresion> NUMERO
%token FIN_LINEA INVALIDO
%type  <expresion> expr
%destructor { delete $$; } <expresion>

/* De menor a mayor precedencia. */
%left '+' '-'
%left '*' '/'
%left '!'

%%

entrada
    : %empty
    | entrada linea              { numero_linea++; }
    ;

linea
    : expr FIN_LINEA             { imprimir_resultado(*$1); delete $1; }
    | FIN_LINEA                  { /* línea vacía: no imprime nada */ }
    | error FIN_LINEA            { imprimir_error(); yyerrok; }
    ;

expr
    : NUMERO                     { $$ = $1; }
    | '(' expr ')'               {
                                   if (mostrar_arbol) {
                                       $2->arbol = derivar(hoja("("), std::move($2->arbol), hoja(")"));
                                   }
                                   $$ = $2;
                                 }
    | expr '!'                   {
                                   $1->valor = factorial($1->valor);
                                   if (mostrar_arbol) {
                                       $1->arbol = derivar(std::move($1->arbol), hoja("!"));
                                   }
                                   $$ = $1;
                                 }
    | expr '*' expr              { $$ = combinar($1, '*', $3, multiplicar($1->valor, $3->valor)); }
    | expr '/' expr              {
                                   if (es_cero($3->valor)) {
                                       anotar_error("división por cero");
                                       /* YYERROR deja a la acción a cargo de estos operandos. */
                                       delete $1;
                                       delete $3;
                                       YYERROR;
                                   }
                                   $$ = combinar($1, '/', $3, dividir($1->valor, $3->valor));
                                 }
    | expr '+' expr              { $$ = combinar($1, '+', $3, sumar($1->valor, $3->valor)); }
    | expr '-' expr              {
                                   if (menor($1->valor, $3->valor)) {
                                       anotar_error("resultado negativo");
                                       delete $1;
                                       delete $3;
                                       YYERROR;
                                   }
                                   $$ = combinar($1, '-', $3, restar($1->valor, $3->valor));
                                 }
    ;

%%

void yyerror(const char*) {
    anotar_error("expresión mal escrita");
}

int main() {
    modo_romano = MODO_ROMANO;   /* lo define el Makefile: 0 en calc_bin, 1 en calc_rom */
    mostrar_arbol = std::getenv("ARBOL") != nullptr;
    yydebug = std::getenv("TRAZA") != nullptr;

    const char* nombre_arbol = modo_romano ? "arbol_rom.txt" : "arbol_bin.txt";
    if (mostrar_arbol) {
        archivo_arbol.open(nombre_arbol);
        if (!archivo_arbol) {
            std::cerr << "error: no se pudo abrir " << nombre_arbol << '\n';
            return 1;
        }
    }

    iniciar_lexer(modo_romano);
    const int estado = yyparse();

    if (mostrar_arbol) {
        archivo_arbol.close();
        if (!archivo_arbol) {
            std::cerr << "error: no se pudo guardar " << nombre_arbol << '\n';
            return 1;
        }
    }
    return estado;
}
