/* Gramática de las calculadoras binaria y romana.
 *
 * El mismo parser sirve para las dos: solo cambian el lexer (qué es un NUMERO)
 * y la forma de imprimir el resultado. Cada línea se evalúa al reducirla; si hay
 * un error, la regla "error FIN_LINEA" descarta el resto de la línea y se sigue
 * con la siguiente.
 */
%{
#include <iostream>
#include "numeros.hpp"

int yylex();
void yyerror(const char*);
void iniciar_lexer(bool romano);

static bool modo_romano;
static int numero_linea = 1;
static std::string error_pendiente;   /* primer error encontrado en la línea */

/* Guarda el primer error de la línea (los siguientes son consecuencia de ese). */
void anotar_error(const std::string& mensaje) {
    if (error_pendiente.empty()) error_pendiente = mensaje;
}

static void imprimir_error() {
    std::cout << "error en línea " << numero_linea << ": " << error_pendiente << "\n";
    error_pendiente.clear();
}

static void imprimir_resultado(const Numero& n) {
    if (!modo_romano) {
        std::cout << n << "\n";
    } else if (es_cero(n) || menor(desde_entero(3999), n)) {
        anotar_error("resultado fuera de 1..3999");
        imprimir_error();
    } else {
        std::cout << entero_a_romano(a_entero(n)) << "\n";
    }
}
%}

%union {
    Numero* num;
}

%token <num> NUMERO
%token FIN_LINEA INVALIDO
%type  <num> expr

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
    : expr FIN_LINEA             { imprimir_resultado(*$1); }
    | FIN_LINEA                  { /* línea vacía: no imprime nada */ }
    | error FIN_LINEA            { imprimir_error(); yyerrok; }
    ;

expr
    : NUMERO                     { $$ = $1; }
    | '(' expr ')'               { $$ = $2; }
    | expr '!'                   { $$ = new Numero(factorial(*$1)); }
    | expr '*' expr              { $$ = new Numero(multiplicar(*$1, *$3)); }
    | expr '/' expr              {
                                   if (es_cero(*$3)) { anotar_error("división por cero"); YYERROR; }
                                   $$ = new Numero(dividir(*$1, *$3));
                                 }
    | expr '+' expr              { $$ = new Numero(sumar(*$1, *$3)); }
    | expr '-' expr              {
                                   if (menor(*$1, *$3)) { anotar_error("resultado negativo"); YYERROR; }
                                   $$ = new Numero(restar(*$1, *$3));
                                 }
    ;

%%

void yyerror(const char*) {
    anotar_error("expresión mal escrita");
}

int main() {
    modo_romano = MODO_ROMANO;   /* lo define el Makefile: 0 en calc_bin, 1 en calc_rom */
    iniciar_lexer(modo_romano);
    return yyparse();
}
