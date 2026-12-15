/* Analizador léxico del subconjunto de C++ (cpp2py). */
%option noyywrap nounput noinput

%{
#include "../comun/traductor.hpp"
#include "cpp2py.tab.hpp"

static int linea = 1;
static int linea_comentario;   /* dónde empezó el último comentario de bloque */

/* Antes de cada acción se anota la línea del token para los mensajes de error. */
#define YY_USER_ACTION yylloc.first_line = yylloc.last_line = linea;
%}

%x COMENTARIO

DIGITOS   [0-9]+
EXPONENTE [eE][+-]?{DIGITOS}
ID        [A-Za-z_][A-Za-z0-9_]*

%%

^[ \t]*"#".*                { /* #include ...: el traductor lo ignora */ }
"using"[ \t]+"namespace"[ \t]+"std"[ \t]*";"   { /* parte fija del esqueleto */ }

"//".*                      { /* comentario de línea */ }
"/*"                        { linea_comentario = linea; BEGIN(COMENTARIO); }
<COMENTARIO>"*/"            { BEGIN(INITIAL); }
<COMENTARIO>\n              { linea++; }
<COMENTARIO>.               { }
<COMENTARIO><<EOF>>         { error("léxico", linea_comentario, "comentario /* sin cerrar"); }

"int"                       { return INT; }
"long"                      { return LONG; }
"double"                    { return DOUBLE; }
"bool"                      { return BOOL; }
"main"                      { return MAIN; }
"return"                    { return RETURN; }
"if"                        { return IF; }
"else"                      { return ELSE; }
"while"                     { return WHILE; }
"cout"                      { return COUT; }
"endl"                      { return ENDL; }
"true"                      { return TRUE; }
"false"                     { return FALSE; }
"factorial"                 { return FACTORIAL; }

"<<"                        { return SALIDA; }
"<="                        { return LE; }
">="                        { return GE; }
"=="                        { return EQ; }
"!="                        { return NE; }
"&&"                        { return AND; }
"||"                        { return OR; }
[-+*/<>!=(){};]             { return yytext[0]; }

{DIGITOS}"."{DIGITOS}?{EXPONENTE}?|"."{DIGITOS}{EXPONENTE}?|{DIGITOS}{EXPONENTE}  {
                              yylval.texto = new std::string(yytext); return LIT_REAL; }
0[0-9]+                     { error("léxico", linea, "literal octal fuera del subconjunto"); }
{DIGITOS}                   { yylval.texto = new std::string(yytext); return LIT_ENTERO; }
{ID}                        { yylval.texto = new std::string(yytext); return ID; }
\"([^"\\\n]|\\.)*\"         { yylval.texto = new std::string(yytext); return LIT_CADENA; }
\"([^"\\\n]|\\.)*           { error("léxico", linea, "cadena sin cerrar"); }

[ \t\r]+                    { }
\n                          { linea++; }
.                           { error("léxico", linea, std::string("carácter no válido '") + yytext + "'"); }

%%
