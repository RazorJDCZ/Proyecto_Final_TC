/* Analizador léxico de las dos calculadoras.
 *
 * Las condiciones de arranque BINARIO y ROMANO eligen qué números se aceptan;
 * main() activa una u otra según el ejecutable (calc_bin o calc_rom).
 */
%option noyywrap nounput noinput

%{
#include "numeros.hpp"
#include "calc.tab.hpp"

void anotar_error(const std::string& mensaje);   /* definida en calc.y */
Expresion* crear_literal(Numero valor, const char* lexema);

static bool hay_texto = false;   /* la línea actual tiene algo escrito */
#define YY_USER_ACTION hay_texto = true;
%}

%s BINARIO ROMANO

/* Numerales romanos válidos de 1 a 3999: millares, centenas, decenas y unidades. */
ROMANO   M{0,3}(CM|CD|D?C{0,3})(XC|XL|L?X{0,3})(IX|IV|V?I{0,3})

%%

<BINARIO>[01]+      { yylval.expresion = crear_literal(normalizar(yytext), yytext); return NUMERO; }
<ROMANO>{ROMANO}    { yylval.expresion = crear_literal(desde_entero(romano_a_entero(yytext)), yytext); return NUMERO; }

[A-Za-z0-9_]+       {
                      /* Cualquier otra palabra es un número mal formado: IIII, VX, IC, 102...
                         Flex elige la coincidencia más larga, así que "IIII" llega aquí
                         y no se parte en "III" + "I". */
                      anotar_error(YY_START == ROMANO ? "numeral romano mal formado"
                                                      : "número binario mal formado");
                      return INVALIDO;
                    }

[-+*/!()]           { return yytext[0]; }
[ \t\r]+            { /* espacios */ }
\n                  { hay_texto = false; return FIN_LINEA; }
.                   { anotar_error(std::string("carácter no reconocido '") + yytext + "'"); return INVALIDO; }

<<EOF>>             {
                      /* Si la última línea no termina en \n, se entrega un FIN_LINEA de cortesía. */
                      if (hay_texto) { hay_texto = false; return FIN_LINEA; }
                      return 0;
                    }

%%

void iniciar_lexer(bool romano) {
    BEGIN(romano ? ROMANO : BINARIO);
}
