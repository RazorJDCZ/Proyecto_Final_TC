/* Analizador léxico del subconjunto de Python (py2cpp).
 *
 * Flex reconoce los tokens normales. La sangría se maneja en la función yylex()
 * del final, que envuelve al scanner de Flex: al empezar cada línea compara su
 * sangría con una pila de niveles y emite INDENT o DEDENT, igual que el
 * intérprete de Python.
 */
%option noyywrap nounput noinput

%{
#include <deque>
#include <vector>
#include "../comun/traductor.hpp"
#include "py2cpp.tab.hpp"

static int linea = 1;
static int ancho_sangria = 0;      /* ancho de la sangría al inicio de la línea */
static const int SANGRIA = 1000;   /* token interno: nunca llega al parser */

#define YY_DECL static int yylex_flex()
#define YY_USER_ACTION yylloc.first_line = yylloc.last_line = linea;

/* Un tab avanza hasta el siguiente múltiplo de 8, como en Python. */
static int medir(const char* s) {
    int ancho = 0;
    for (; *s; s++) ancho = (*s == '\t') ? (ancho / 8 + 1) * 8 : ancho + 1;
    return ancho;
}

static std::string comillas_dobles(const std::string& s);
%}

DIGITOS   [0-9]+
EXPONENTE [eE][+-]?{DIGITOS}

%%

^[ \t]*("#".*)?\r?\n        { linea++;  /* línea en blanco o solo comentario: no cuenta */ }
^[ \t]+                     { ancho_sangria = medir(yytext); return SANGRIA; }

"from"[ \t]+"math"[ \t]+"import"[ \t]+"factorial"   { return IMPORTAR; }
"if"                        { return IF; }
"elif"                      { return ELIF; }
"else"                      { return ELSE; }
"while"                     { return WHILE; }
"print"                     { return PRINT; }
"pass"                      { return PASS; }
"True"                      { return TRUE; }
"False"                     { return FALSE; }
"and"                       { return AND; }
"or"                        { return OR; }
"not"                       { return NOT; }
"factorial"                 { return FACTORIAL; }
"int"                       { return INT; }
"float"                     { return FLOAT; }
"bool"                      { return BOOL; }

"//"                        { return DIVENT; }
"<="                        { return LE; }
">="                        { return GE; }
"=="                        { return EQ; }
"!="                        { return NE; }
[-+*/<>=():]                { return yytext[0]; }

{DIGITOS}"."{DIGITOS}?{EXPONENTE}?|"."{DIGITOS}{EXPONENTE}?|{DIGITOS}{EXPONENTE}  {
                              yylval.texto = new std::string(yytext); return LIT_REAL; }
{DIGITOS}                   { yylval.texto = new std::string(yytext); return LIT_ENTERO; }
[A-Za-z_][A-Za-z0-9_]*      { yylval.texto = new std::string(yytext); return ID; }
\"([^"\\\n]|\\.)*\"         { yylval.texto = new std::string(yytext); return LIT_CADENA; }
'([^'\\\n]|\\.)*'           { yylval.texto = new std::string(comillas_dobles(yytext)); return LIT_CADENA; }
\"([^"\\\n]|\\.)*|'([^'\\\n]|\\.)*   { error("léxico", linea, "cadena sin cerrar"); }

"#".*                       { /* comentario al final de una línea */ }
[ \t\r]+                    { }
\n                          { linea++; return NEWLINE; }
.                           { error("léxico", linea, std::string("carácter no válido '") + yytext + "'"); }

%%

/* 'hola' -> "hola" (C++ solo usa comillas dobles para cadenas). */
static std::string comillas_dobles(const std::string& s) {
    std::string r = "\"";
    for (size_t i = 1; i + 1 < s.size(); i++) {
        if (s[i] == '\\' && s[i + 1] == '\'') { r += '\''; i++; }
        else if (s[i] == '\\') { r += s[i]; r += s[++i]; }
        else if (s[i] == '"') r += "\\\"";
        else r += s[i];
    }
    return r + "\"";
}

/* ---------- Sangría: INDENT y DEDENT con una pila de niveles ---------- */

struct Token { int tipo; YYSTYPE valor; YYLTYPE lugar; std::string texto; };

std::string ultimo_token;   /* lo usa yyerror() en py2cpp.y */

static std::deque<Token> pendientes;          /* tokens listos para entregar al parser */
static std::vector<int> niveles = {0};        /* la pila de sangrías abiertas */
static bool inicio_de_linea = true;

static void encolar(int tipo) {
    std::string texto = tipo == INDENT  ? "una sangría"
                      : tipo == DEDENT  ? "el fin de un bloque"
                      : tipo == NEWLINE ? "el fin de la línea"
                      : tipo == 0       ? "el final del archivo"
                      : "'" + std::string(yytext) + "'";
    pendientes.push_back({tipo, yylval, yylloc, texto});
}

static void procesar_sangria(int ancho) {
    if (ancho > niveles.back()) {               /* más sangrada: se abre un bloque */
        niveles.push_back(ancho);
        encolar(INDENT);
        return;
    }
    while (ancho < niveles.back()) {            /* menos sangrada: se cierra un bloque por nivel */
        niveles.pop_back();
        encolar(DEDENT);
    }
    if (ancho != niveles.back())
        error("léxico", linea, "la sangría no coincide con ningún bloque abierto");
}

/* La función que llama el parser. */
int yylex() {
    if (pendientes.empty()) {
        int t = yylex_flex();
        if (inicio_de_linea && t != 0) {
            int ancho = 0;
            if (t == SANGRIA) { ancho = ancho_sangria; t = yylex_flex(); }
            if (t != 0) {
                procesar_sangria(ancho);
                inicio_de_linea = false;
            }
        }
        if (t == 0) {                           /* fin del archivo */
            if (!inicio_de_linea) encolar(NEWLINE);   /* la última línea no tenía \n */
            inicio_de_linea = true;
            while (niveles.size() > 1) { niveles.pop_back(); encolar(DEDENT); }
            encolar(0);
        } else {
            encolar(t);
            if (t == NEWLINE) inicio_de_linea = true;
        }
    }
    Token siguiente = pendientes.front();
    pendientes.pop_front();
    yylval = siguiente.valor;
    yylloc = siguiente.lugar;
    ultimo_token = siguiente.texto;
    return siguiente.tipo;
}
