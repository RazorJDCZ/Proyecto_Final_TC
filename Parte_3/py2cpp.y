/* py2cpp: traductor del subconjunto de Python a C++.
 *
 * Igual que en cpp2py, cada regla arma el código C++ de su parte a partir del de
 * sus hijos. INDENT y DEDENT (los genera el lexer) cumplen el papel de { y }.
 * Todas las variables se declaran al inicio de main con el tipo de su primera
 * asignación; así una variable asignada por primera vez dentro de un if o un
 * while también existe después del bloque.
 */
%{
#include <map>
#include <set>
#include <vector>
#include "../comun/traductor.hpp"

int yylex();
void yyerror(const char*);
extern std::string ultimo_token;   /* texto del último token leído (para los errores) */

/* Precedencias de C++, de menor a mayor. */
enum { C_OR = 1, C_AND, C_IGUAL, C_REL, C_SUMA, C_MULT, C_UNARIO };

/* ---------- Tabla de símbolos ---------- */

static std::map<std::string, Tipo> tabla;    /* tipo de cada variable (el de su primera asignación) */
static std::vector<std::string> orden;       /* variables en orden de aparición, para declararlas */
static bool importa_factorial = false;
static bool imprime_real = false;           /* algún print recibe un float */
static std::string traduccion;

/* Un nombre válido en Python puede ser palabra reservada en C++: se le agrega "_". */
static std::string nombre_cpp(const std::string& nombre) {
    static const std::set<std::string> reservadas = {
        "alignas", "alignof", "and_eq", "asm", "auto", "bitand", "bitor", "case", "catch",
        "char", "char16_t", "char32_t", "compl", "const", "constexpr", "const_cast",
        "decltype", "default", "delete", "do", "double", "dynamic_cast", "enum", "explicit",
        "export", "extern", "false", "friend", "goto", "inline", "long", "mutable",
        "namespace", "new", "noexcept", "not_eq", "nullptr", "operator", "or_eq", "private",
        "protected", "public", "register", "reinterpret_cast", "short", "signed", "sizeof",
        "static", "static_assert", "static_cast", "struct", "switch", "template", "this",
        "thread_local", "throw", "true", "typedef", "typeid", "typename", "union",
        "unsigned", "using", "virtual", "void", "volatile", "wchar_t", "xor", "xor_eq",
        "main", "std", "cout", "endl"};
    return reservadas.count(nombre) ? nombre + "_" : nombre;
}

static std::string tipo_cpp(Tipo t) {
    return t == ENTERO ? "long long" : t == REAL ? "double" : "bool";
}

static std::string valor_inicial(Tipo t) {
    return t == ENTERO ? "0" : t == REAL ? "0.0" : "false";
}

/* ---------- Tipos y expresiones ---------- */

static void no_cadena(const Expr* e, int linea) {
    if (e->tipo == CADENA) error("semántico", linea, "una cadena solo puede aparecer en print");
}

static Tipo tipo_aritmetico(const Expr* a, const Expr* b, int linea) {
    no_cadena(a, linea);
    no_cadena(b, linea);
    return (a->tipo == REAL || b->tipo == REAL) ? REAL : ENTERO;
}

/* Operador binario asociativo a la izquierda (ver cpp2py.y). */
static Expr* binaria(const Expr* a, const std::string& op, const Expr* b, Tipo tipo, int prec) {
    return nueva_expr(parentesis(a, prec) + " " + op + " " + parentesis(b, prec + 1), tipo, prec);
}

static Expr* aritmetica(const Expr* a, const std::string& op, const Expr* b, int prec, int linea) {
    Expr* r = binaria(a, op, b, tipo_aritmetico(a, b, linea), prec);
    r->no_negativo = a->no_negativo && b->no_negativo && op != "-";
    return r;
}

/* "/" de Python siempre es real: entre enteros se convierte un operando a double. */
static Expr* division_real(const Expr* a, const Expr* b, int linea) {
    if (tipo_aritmetico(a, b, linea) == REAL) return binaria(a, "/", b, REAL, C_MULT);
    return nueva_expr("(double)" + parentesis(a, C_UNARIO) + " / " + parentesis(b, C_MULT + 1), REAL, C_MULT);
}

/* "//" de Python redondea hacia abajo; "/" de C++ entre enteros trunca hacia cero. */
static Expr* division_entera(const Expr* a, const Expr* b, int linea) {
    if (tipo_aritmetico(a, b, linea) == REAL) error("semántico", linea, "// solo se traduce entre enteros");
    if (a->no_negativo && b->no_negativo) {          /* sin negativos ambos coinciden */
        Expr* r = binaria(a, "/", b, ENTERO, C_MULT);
        r->no_negativo = true;
        return r;
    }
    /* Caso general (punto extra): al cociente truncado se le resta 1 cuando la
       división no es exacta y los signos son distintos. */
    std::string A = parentesis(a, ATOMO), B = parentesis(b, ATOMO);
    std::string q = A + " / " + B;
    return nueva_expr(q + " - (" + q + " * " + B + " != " + A +
                      " && (" + A + " < 0) != (" + B + " < 0))", ENTERO, C_SUMA);
}

/* En Python todas las comparaciones tienen la misma precedencia; en C++ == y !=
   están por debajo de < y >. Con operandos de nivel aritmético no hay ambigüedad. */
static Expr* comparacion(const Expr* a, const std::string& op, const Expr* b, int linea) {
    no_cadena(a, linea);
    no_cadena(b, linea);
    int prec = (op == "==" || op == "!=") ? C_IGUAL : C_REL;
    return nueva_expr(parentesis(a, C_SUMA) + " " + op + " " + parentesis(b, C_SUMA), BOOLEANO, prec);
}

/* "x and y" de Python devuelve uno de los operandos; "x && y" de C++ da un bool.
   Solo coinciden si los dos operandos son bool, así que se exige eso. */
static Expr* logica(const Expr* a, const std::string& op, const Expr* b, int prec, int linea) {
    if (a->tipo != BOOLEANO || b->tipo != BOOLEANO)
        error("semántico", linea, "and/or solo se traducen con operandos bool (use bool(...))");
    return binaria(a, op, b, BOOLEANO, prec);
}

/* int(e), float(e) y bool(e) de Python se traducen como conversiones de C++. */
static Expr* convertir(const Expr* e, Tipo destino, int linea) {
    no_cadena(e, linea);
    if (e->tipo == destino) return nueva_expr(e->codigo, e->tipo, e->prec, e->no_negativo);
    return nueva_expr("(" + tipo_cpp(destino) + ")(" + e->codigo + ")", destino, C_UNARIO);
}

/* print(True) imprime True y cout << true imprime 1: se usa el operador ?:
   Un float lo imprime Python con todas sus cifras y cout solo con 6
   (1234567.5 sale 1.23457e+06); por eso main fija cout.precision(15). */
static std::string imprimir(const Expr* e) {
    if (e->tipo == REAL) imprime_real = true;
    if (e->tipo == BOOLEANO) return "cout << (" + e->codigo + " ? \"True\" : \"False\") << endl;\n";
    return "cout << " + parentesis(e, C_SUMA) + " << endl;\n";
}

static std::string condicion(const Expr* e, int linea) {
    no_cadena(e, linea);
    return e->codigo;
}

static std::string bloque(const std::string& cuerpo) {
    return "{\n" + indentar(cuerpo) + "}";
}
%}

%locations
%define parse.trace   /* TRAZA=1 muestra tokens y reducciones (para la presentación) */

%union {
    std::string* texto;
    Expr* expr;
}

%token IMPORTAR IF ELIF ELSE WHILE PRINT PASS TRUE FALSE FACTORIAL INT FLOAT BOOL
%token NEWLINE INDENT DEDENT DIVENT LE GE EQ NE
%token AND OR NOT
%token <texto> ID LIT_ENTERO LIT_REAL LIT_CADENA

%type <expr> expr
%type <texto> sents sent simple suite elifs sino

/* Operadores de Python, de menor a mayor precedencia. Las comparaciones son
   %nonassoc: "a < b < c" (comparación encadenada) queda fuera del subconjunto. */
%left OR
%left AND
%right NOT
%nonassoc '<' '>' LE GE EQ NE
%left '+' '-'
%left '*' '/' DIVENT
%right UMENOS

%%

programa
    : cabecera sents                {
          traduccion = "#include <iostream>\n#include \"factorial.h\"\nusing namespace std;\n\nint main() {\n";
          for (const std::string& nombre : orden)
              traduccion += "    " + tipo_cpp(tabla[nombre]) + " " + nombre_cpp(nombre) + " = " + valor_inicial(tabla[nombre]) + ";\n";
          if (imprime_real) traduccion += "    cout.precision(15);\n";
          traduccion += indentar(*$2) + "    return 0;\n}\n";
      }
    ;

cabecera
    : %empty
    | IMPORTAR NEWLINE              { importa_factorial = true; }
    ;

sents
    : %empty                        { $$ = new std::string(); }
    | sents sent                    { $$ = $1; *$$ += *$2; }
    ;

sent
    : simple NEWLINE                { $$ = $1; }
    | IF expr ':' suite elifs sino  {
          $$ = new std::string("if (" + condicion($2, @2.first_line) + ") " + bloque(*$4) + *$5 + *$6 + "\n");
      }
    | WHILE expr ':' suite          {
          $$ = new std::string("while (" + condicion($2, @2.first_line) + ") " + bloque(*$4) + "\n");
      }
    ;

simple
    : ID '=' expr                   {
          no_cadena($3, @3.first_line);
          auto it = tabla.find(*$1);
          if (it == tabla.end()) {               /* primera asignación: declara la variable */
              tabla[*$1] = $3->tipo;
              orden.push_back(*$1);
          } else if (it->second != $3->tipo) {
              error("semántico", @1.first_line, "la variable '" + *$1 + "' es " + nombre_tipo(it->second) +
                                                " y se le asigna un valor " + nombre_tipo($3->tipo));
          }
          $$ = new std::string(nombre_cpp(*$1) + " = " + $3->codigo + ";\n");
      }
    | PRINT '(' expr ')'            { $$ = new std::string(imprimir($3)); }
    | PASS                          { $$ = new std::string(); }
    ;

/* Un bloque: en la misma línea (if x: pass) o en las líneas siguientes, más sangradas. */
suite
    : simple NEWLINE                { $$ = $1; }
    | NEWLINE INDENT sents DEDENT   { $$ = $3; }
    ;

elifs
    : %empty                        { $$ = new std::string(); }
    | elifs ELIF expr ':' suite     {
          $$ = new std::string(*$1 + " else if (" + condicion($3, @3.first_line) + ") " + bloque(*$5));
      }
    ;

sino
    : %empty                        { $$ = new std::string(); }
    | ELSE ':' suite                { $$ = new std::string(" else " + bloque(*$3)); }
    ;

expr
    : LIT_ENTERO                    { $$ = nueva_expr(*$1, ENTERO, ATOMO, true); }
    | LIT_REAL                      { $$ = nueva_expr(*$1, REAL, ATOMO, true); }
    | TRUE                          { $$ = nueva_expr("true", BOOLEANO, ATOMO, true); }
    | FALSE                         { $$ = nueva_expr("false", BOOLEANO, ATOMO, true); }
    | LIT_CADENA                    { $$ = nueva_expr(*$1, CADENA, ATOMO); }
    | ID                            {
          auto it = tabla.find(*$1);
          if (it == tabla.end())
              error("semántico", @1.first_line, "la variable '" + *$1 + "' se usa antes de asignarle un valor");
          $$ = nueva_expr(nombre_cpp(*$1), it->second, ATOMO);
      }
    | '(' expr ')'                  { $$ = $2; }
    | FACTORIAL '(' expr ')'        {
          if (!importa_factorial)
              error("semántico", @1.first_line, "factorial se usa sin 'from math import factorial'");
          if ($3->tipo == REAL || $3->tipo == CADENA)
              error("semántico", @3.first_line, std::string("factorial requiere un entero, no un ") + nombre_tipo($3->tipo));
          $$ = nueva_expr("factorial(" + $3->codigo + ")", ENTERO, ATOMO, true);
      }
    | INT '(' expr ')'              { $$ = convertir($3, ENTERO, @3.first_line); }
    | FLOAT '(' expr ')'            { $$ = convertir($3, REAL, @3.first_line); }
    | BOOL '(' expr ')'             { $$ = convertir($3, BOOLEANO, @3.first_line); }
    | '-' expr %prec UMENOS         {
          no_cadena($2, @2.first_line);
          std::string operando = parentesis($2, C_UNARIO);
          if (operando[0] == '-') operando = "(" + operando + ")";   /* "--x" sería el decremento de C++ */
          $$ = nueva_expr("-" + operando, $2->tipo == REAL ? REAL : ENTERO, C_UNARIO);
      }
    | NOT expr                      {
          /* not a == b es not (a == b): como ! tiene más precedencia en C++, queda !(a == b). */
          no_cadena($2, @2.first_line);
          $$ = nueva_expr("!" + parentesis($2, C_UNARIO), BOOLEANO, C_UNARIO);
      }
    | expr '*' expr                 { $$ = aritmetica($1, "*", $3, C_MULT, @2.first_line); }
    | expr '/' expr                 { $$ = division_real($1, $3, @2.first_line); }
    | expr DIVENT expr              { $$ = division_entera($1, $3, @2.first_line); }
    | expr '+' expr                 { $$ = aritmetica($1, "+", $3, C_SUMA, @2.first_line); }
    | expr '-' expr                 { $$ = aritmetica($1, "-", $3, C_SUMA, @2.first_line); }
    | expr '<' expr                 { $$ = comparacion($1, "<", $3, @2.first_line); }
    | expr '>' expr                 { $$ = comparacion($1, ">", $3, @2.first_line); }
    | expr LE expr                  { $$ = comparacion($1, "<=", $3, @2.first_line); }
    | expr GE expr                  { $$ = comparacion($1, ">=", $3, @2.first_line); }
    | expr EQ expr                  { $$ = comparacion($1, "==", $3, @2.first_line); }
    | expr NE expr                  { $$ = comparacion($1, "!=", $3, @2.first_line); }
    | expr AND expr                 { $$ = logica($1, "&&", $3, C_AND, @2.first_line); }
    | expr OR expr                  { $$ = logica($1, "||", $3, C_OR, @2.first_line); }
    ;

%%

void yyerror(const char*) {
    error("sintáctico", yylloc.first_line, "no se esperaba " + ultimo_token);
}

int main() {
    yydebug = std::getenv("TRAZA") != nullptr;
    yyparse();
    std::cout << traduccion;
    return 0;
}
