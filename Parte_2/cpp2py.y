/* cpp2py: traductor del subconjunto de C++ a Python.
 *
 * Cada regla arma el código Python de su parte a partir del de sus hijos:
 *   - una expresión produce un Expr {código Python, tipo, precedencia},
 *   - una sentencia produce un Sent {líneas de Python}.
 * La tabla de símbolos guarda el tipo de cada variable; con esos tipos se decide
 * cómo traducir la división, la impresión de bool y las conversiones.
 */
%{
#include <map>
#include <set>
#include <vector>
#include "../comun/traductor.hpp"

int yylex();
void yyerror(const char*);
extern char* yytext;

/* Precedencias de Python, de menor a mayor. */
enum { P_OR = 1, P_AND, P_NOT, P_COMP, P_SUMA, P_MULT, P_UNARIO };

/* ---------- Tabla de símbolos ---------- */

struct Variable {
    Tipo tipo;
    bool visible;    /* false cuando ya se cerró el bloque donde se declaró */
    bool asignada;   /* ya recibió un valor antes de este punto del programa */
};

static std::map<std::string, Variable> tabla;
static std::vector<std::vector<std::string>> ambitos;   /* variables declaradas en cada bloque abierto */

static void abrir_ambito() { ambitos.push_back({}); }

static void cerrar_ambito() {
    for (const std::string& nombre : ambitos.back()) tabla[nombre].visible = false;
    ambitos.pop_back();
}

static void declarar(const std::string& nombre, Tipo tipo, bool asignada, int linea) {
    /* En el subconjunto cada nombre se declara una sola vez en todo el programa. */
    if (tabla.count(nombre)) error("semántico", linea, "la variable '" + nombre + "' ya fue declarada");
    tabla[nombre] = {tipo, true, asignada};
    ambitos.back().push_back(nombre);
}

static Variable& buscar(const std::string& nombre, int linea) {
    auto it = tabla.find(nombre);
    if (it == tabla.end() || !it->second.visible)
        error("semántico", linea, "la variable '" + nombre + "' no está declarada");
    return it->second;
}

/* Un nombre válido en C++ puede ser palabra reservada en Python: se le agrega "_". */
static std::string nombre_py(const std::string& nombre) {
    static const std::set<std::string> reservadas = {
        "False", "None", "True", "as", "assert", "async", "await", "def", "del", "elif",
        "except", "finally", "from", "global", "import", "in", "is", "lambda", "nonlocal",
        "pass", "raise", "with", "yield", "print", "int", "float", "bool", "math",
        "and", "or", "not"};
    return reservadas.count(nombre) ? nombre + "_" : nombre;
}

/* ---------- Tipos y expresiones ---------- */

static bool usa_factorial = false;
static std::string traduccion;

static void no_cadena(const Expr* e, int linea) {
    if (e->tipo == CADENA) error("semántico", linea, "una cadena solo puede aparecer en cout");
}

/* bool se comporta como entero en la aritmética (true + 1 vale 2 en ambos lenguajes). */
static Tipo tipo_aritmetico(const Expr* a, const Expr* b, int linea) {
    no_cadena(a, linea);
    no_cadena(b, linea);
    return (a->tipo == REAL || b->tipo == REAL) ? REAL : ENTERO;
}

/* Operador binario asociativo a la izquierda: el operando derecho necesita
   precedencia estrictamente mayor, así a - (b - c) conserva sus paréntesis. */
static Expr* binaria(const Expr* a, const std::string& op, const Expr* b, Tipo tipo, int prec) {
    return nueva_expr(parentesis(a, prec) + " " + op + " " + parentesis(b, prec + 1), tipo, prec);
}

static Expr* aritmetica(const Expr* a, const std::string& op, const Expr* b, int prec, int linea) {
    Expr* r = binaria(a, op, b, tipo_aritmetico(a, b, linea), prec);
    r->no_negativo = a->no_negativo && b->no_negativo && op != "-";
    return r;
}

static Expr* division(const Expr* a, const Expr* b, int linea) {
    /* Con algún double, la división de C++ es real, igual que "/" en Python. */
    if (tipo_aritmetico(a, b, linea) == REAL) return binaria(a, "/", b, REAL, P_MULT);

    /* Entre enteros C++ trunca hacia cero y Python (//) redondea hacia abajo.
       Si ningún operando es negativo, ambos coinciden. */
    if (a->no_negativo && b->no_negativo) {
        Expr* r = binaria(a, "//", b, ENTERO, P_MULT);
        r->no_negativo = true;
        return r;
    }
    /* Caso general (punto extra): el piso queda una unidad por debajo del
       truncamiento cuando la división no es exacta y los signos son distintos.
       Como las expresiones no tienen efectos secundarios, a y b se pueden repetir. */
    std::string A = parentesis(a, ATOMO), B = parentesis(b, ATOMO);
    std::string q = A + " // " + B;
    return nueva_expr(q + " + int(" + q + " * " + B + " != " + A +
                      " and (" + A + " < 0) != (" + B + " < 0))", ENTERO, P_SUMA);
}

static Expr* comparacion(const Expr* a, const std::string& op, const Expr* b, int linea) {
    no_cadena(a, linea);
    no_cadena(b, linea);
    /* En Python a < b < c es una comparación encadenada; en C++ es (a < b) < c.
       Por eso los dos operandos necesitan precedencia mayor que la de comparación. */
    return nueva_expr(parentesis(a, P_COMP + 1) + " " + op + " " + parentesis(b, P_COMP + 1),
                      BOOLEANO, P_COMP);
}

/* En C++ a && b es un bool; en Python a and b devuelve uno de sus operandos.
   Un operando que no es bool se envuelve en bool(...) para que el resultado sea igual. */
static const Expr* como_bool(const Expr* e) {
    return e->tipo == BOOLEANO ? e : nueva_expr("bool(" + e->codigo + ")", BOOLEANO, ATOMO);
}

static Expr* logica(const Expr* a, const std::string& op, const Expr* b, int prec, int linea) {
    no_cadena(a, linea);
    no_cadena(b, linea);
    return binaria(como_bool(a), op, como_bool(b), BOOLEANO, prec);
}

/* Conversión implícita de C++ al asignar (int x = 2.7 guarda 2), explícita en Python. */
static const Expr* convertir(const Expr* e, Tipo destino, int linea) {
    no_cadena(e, linea);
    if (e->tipo == destino) return e;
    std::string funcion = destino == ENTERO ? "int" : destino == REAL ? "float" : "bool";
    return nueva_expr(funcion + "(" + e->codigo + ")", destino, ATOMO);
}

static std::string valor_inicial(Tipo t) {
    return t == ENTERO ? "0" : t == REAL ? "0.0" : "False";
}

/* cout << true imprime 1, print(True) imprime True: se imprime int(b). */
static std::string imprimir(const Expr* e) {
    if (e->tipo == BOOLEANO) return "print(int(" + e->codigo + "))\n";
    return "print(" + e->codigo + ")\n";
}

static std::string condicion(const Expr* e, int linea) {
    no_cadena(e, linea);
    return e->codigo;
}

/* Cuerpo de un if/while: un nivel más de sangría; vacío se traduce como pass. */
static std::string cuerpo(const Sent* s) {
    return s->codigo.empty() ? "    pass\n" : indentar(s->codigo);
}
%}

%locations
%define parse.trace   /* TRAZA=1 muestra tokens y reducciones (para la presentación) */

%union {
    std::string* texto;
    Expr* expr;
    Sent* sent;
    Tipo tipo;
}

%token INT LONG DOUBLE BOOL MAIN RETURN IF ELSE WHILE COUT ENDL TRUE FALSE FACTORIAL
%token SALIDA LE GE EQ NE AND OR
%token <texto> ID LIT_ENTERO LIT_REAL LIT_CADENA

%type <expr> expr
%type <sent> sent bloque
%type <texto> sents
%type <tipo> tipo

/* Else colgante: la regla del if sin else tiene menor precedencia que el token
   ELSE, así Bison prefiere desplazar el else y lo asocia al if más cercano. */
%nonassoc SIN_ELSE
%nonassoc ELSE

/* Operadores de C++, de menor a mayor precedencia. */
%left OR
%left AND
%left EQ NE
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/'
%right '!' UMENOS

%%

programa
    : INT MAIN '(' ')' '{'          { abrir_ambito(); }
      sents RETURN LIT_ENTERO ';' '}' {
          if (*$9 != "0") error("semántico", @9.first_line, "main debe terminar con return 0;");
          traduccion = (usa_factorial ? "from math import factorial\n\n" : "") + *$7;
      }
    ;

sents
    : %empty                        { $$ = new std::string(); }
    | sents sent                    { $$ = $1; *$$ += $2->codigo; }
    ;

sent
    : tipo ID ';'                   {
          declarar(*$2, $1, false, @2.first_line);
          $$ = nueva_sent(nombre_py(*$2) + " = " + valor_inicial($1) + "\n");
      }
    | tipo ID '=' expr ';'          {
          const Expr* valor = convertir($4, $1, @4.first_line);
          declarar(*$2, $1, true, @2.first_line);
          $$ = nueva_sent(nombre_py(*$2) + " = " + valor->codigo + "\n");
      }
    | ID '=' expr ';'               {
          Variable& v = buscar(*$1, @1.first_line);
          const Expr* valor = convertir($3, v.tipo, @3.first_line);
          v.asignada = true;
          $$ = nueva_sent(nombre_py(*$1) + " = " + valor->codigo + "\n");
      }
    | COUT SALIDA expr SALIDA ENDL ';' { $$ = nueva_sent(imprimir($3)); }
    | IF '(' expr ')' sent %prec SIN_ELSE {
          $$ = nueva_sent("if " + condicion($3, @3.first_line) + ":\n" + cuerpo($5), true);
      }
    | IF '(' expr ')' sent ELSE sent {
          std::string codigo = "if " + condicion($3, @3.first_line) + ":\n" + cuerpo($5);
          if ($7->es_if) codigo += "el" + $7->codigo;        /* else if (...)  ->  elif ...: */
          else           codigo += "else:\n" + cuerpo($7);
          $$ = nueva_sent(codigo, true);
      }
    | WHILE '(' expr ')' sent       {
          $$ = nueva_sent("while " + condicion($3, @3.first_line) + ":\n" + cuerpo($5));
      }
    | bloque                        { $$ = $1; }
    | ';'                           { $$ = nueva_sent(""); }
    ;

bloque
    : '{'                           { abrir_ambito(); }
      sents '}'                     { cerrar_ambito(); $$ = nueva_sent(*$3); }
    ;

tipo
    : INT                           { $$ = ENTERO; }
    | LONG LONG                     { $$ = ENTERO; }
    | DOUBLE                        { $$ = REAL; }
    | BOOL                          { $$ = BOOLEANO; }
    ;

expr
    : LIT_ENTERO                    { $$ = nueva_expr(*$1, ENTERO, ATOMO, true); }
    | LIT_REAL                      { $$ = nueva_expr(*$1, REAL, ATOMO, true); }
    | TRUE                          { $$ = nueva_expr("True", BOOLEANO, ATOMO, true); }
    | FALSE                         { $$ = nueva_expr("False", BOOLEANO, ATOMO, true); }
    | LIT_CADENA                    { $$ = nueva_expr(*$1, CADENA, ATOMO); }
    | ID                            {
          Variable& v = buscar(*$1, @1.first_line);
          if (!v.asignada) error("semántico", @1.first_line, "la variable '" + *$1 + "' se usa sin haberle asignado un valor");
          $$ = nueva_expr(nombre_py(*$1), v.tipo, ATOMO);
      }
    | '(' expr ')'                  { $$ = $2; }
    | FACTORIAL '(' expr ')'        {
          if ($3->tipo == REAL || $3->tipo == CADENA)
              error("semántico", @3.first_line, std::string("factorial requiere un entero, no un ") + nombre_tipo($3->tipo));
          usa_factorial = true;
          $$ = nueva_expr("factorial(" + $3->codigo + ")", ENTERO, ATOMO, true);
      }
    | '-' expr %prec UMENOS         {
          no_cadena($2, @2.first_line);
          std::string operando = parentesis($2, P_UNARIO);
          if (operando[0] == '-') operando = "(" + operando + ")";   /* -(-x) en vez de --x, más legible */
          $$ = nueva_expr("-" + operando, $2->tipo == REAL ? REAL : ENTERO, P_UNARIO);
      }
    | '!' expr                      {
          /* not tiene menor precedencia en Python que ! en C++: parentesis() lo resuelve. */
          no_cadena($2, @2.first_line);
          $$ = nueva_expr("not " + parentesis($2, P_NOT), BOOLEANO, P_NOT);
      }
    | expr '*' expr                 { $$ = aritmetica($1, "*", $3, P_MULT, @2.first_line); }
    | expr '/' expr                 { $$ = division($1, $3, @2.first_line); }
    | expr '+' expr                 { $$ = aritmetica($1, "+", $3, P_SUMA, @2.first_line); }
    | expr '-' expr                 { $$ = aritmetica($1, "-", $3, P_SUMA, @2.first_line); }
    | expr '<' expr                 { $$ = comparacion($1, "<", $3, @2.first_line); }
    | expr '>' expr                 { $$ = comparacion($1, ">", $3, @2.first_line); }
    | expr LE expr                  { $$ = comparacion($1, "<=", $3, @2.first_line); }
    | expr GE expr                  { $$ = comparacion($1, ">=", $3, @2.first_line); }
    | expr EQ expr                  { $$ = comparacion($1, "==", $3, @2.first_line); }
    | expr NE expr                  { $$ = comparacion($1, "!=", $3, @2.first_line); }
    | expr AND expr                 { $$ = logica($1, "and", $3, P_AND, @2.first_line); }
    | expr OR expr                  { $$ = logica($1, "or", $3, P_OR, @2.first_line); }
    ;

%%

void yyerror(const char*) {
    std::string token = yytext[0] ? "'" + std::string(yytext) + "'" : "el final del archivo";
    error("sintáctico", yylloc.first_line, "no se esperaba " + token);
}

int main() {
    yydebug = std::getenv("TRAZA") != nullptr;
    yyparse();
    std::cout << traduccion;
    return 0;
}
