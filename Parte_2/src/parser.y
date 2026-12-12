%require "3.8"
%skeleton "lalr1.cc"
%define api.namespace {cpp2py}
%define api.parser.class {Parser}
%define api.value.type variant
%define parse.error custom
%define parse.lac full
%locations
%param { Translation& translation }

%code requires {
    #include "translation.hpp"
}

%code provides {
    int yylex(cpp2py::Parser::semantic_type* value, cpp2py::Parser::location_type* location,
              cpp2py::Translation& translation);
}

%token INT "int" LONG "long" DOUBLE "double" BOOL "bool"
%token MAIN "main" USING "using" NAMESPACE "namespace" STD "std" RETURN "return"
%token IF "if" ELSE "else" WHILE "while"
%token COUT "cout" ENDL "endl" OUT "<<" QUALIFIER "::"
%token TRUE "true" FALSE "false" FACTORIAL "factorial"
%token LE "<=" GE ">=" EQ "==" NE "!=" AND "&&" OR "||"
%token <std::string> INTEGER "literal entero" REAL "literal double"
%token <std::string> IDENTIFIER "identificador"
%token <Expression> STRING "cadena"

%nonassoc IF_WITHOUT_ELSE
%nonassoc ELSE
%left OR
%left AND
%left EQ NE
%left '<' '>' LE GE
%left '+' '-'
%left '*' '/'
%right '!' UMINUS

%type <Statement> statement
%type <Statements> statements body
%type <SymbolId> declaration
%type <Type> type
%type <Expression> expression arithmetic output output_string if_header while_header
%type <std::string> precision

%%

program:
    preamble INT MAIN '(' ')' '{' scope statements RETURN INTEGER ';' '}' {
        if ($10 != "0") {
            throw TranslationError(ErrorKind::syntax, @10.begin.line, "main debe terminar con return 0;");
        }
        translation.close_scope();
        translation.set_program(std::move($8));
    }
  ;

preamble:
    %empty
  | preamble USING NAMESPACE STD ';'
  ;

scope:
    %empty { translation.open_scope(); }
  ;

statements:
    %empty { $$ = {}; }
  | statements statement {
        $1.push_back(std::move($2));
        $$ = std::move($1);
    }
  ;

body:
    scope statement {
        translation.close_scope();
        $$.push_back(std::move($2));
    }
  ;

if_header:
    IF '(' expression ')' { $$ = condition(std::move($3)); }
  ;

while_header:
    WHILE '(' expression ')' { $$ = condition(std::move($3)); }
  ;

statement:
    '{' scope statements '}' {
        translation.close_scope();
        $$ = {Statement::Kind::block, std::nullopt, 0, std::move($3), {}};
    }
  | declaration ';' {
        $$ = {Statement::Kind::declaration, std::nullopt, $1, {}, {}};
    }
  | declaration '=' expression ';' {
        $$ = translation.store(Statement::Kind::declaration, $1, std::move($3), @3.begin.line);
    }
  | IDENTIFIER '=' expression ';' {
        const auto id = translation.lookup($1, @1.begin.line);
        $$ = translation.store(Statement::Kind::assignment, id, std::move($3), @3.begin.line);
    }
  | stream OUT output OUT endline ';' {
        $$ = {Statement::Kind::print, std::move($3), 0, {}, {}};
    }
  | stream OUT precision OUT arithmetic OUT precision OUT endline ';' {
        if ($3 != "17" || $7 != "6") {
            throw TranslationError(ErrorKind::syntax, @3.begin.line,
                                   "se esperaba setprecision(17) y después setprecision(6)");
        }
        if ($5.type != Type::real) {
            throw TranslationError(ErrorKind::semantic, @5.begin.line, "setprecision requiere imprimir un double");
        }
        $$ = {Statement::Kind::precise_print, std::move($5), 0, {}, {}};
    }
  | if_header body %prec IF_WITHOUT_ELSE {
        $$ = {Statement::Kind::conditional, std::move($1), 0, std::move($2), {}};
    }
  | if_header body ELSE body {
        $$ = {Statement::Kind::conditional, std::move($1), 0, std::move($2), std::move($4)};
    }
  | while_header body {
        $$ = {Statement::Kind::loop, std::move($1), 0, std::move($2), {}};
    }
  ;

declaration:
    type IDENTIFIER { $$ = translation.declare($1, std::move($2), @2.begin.line); }
  ;

type:
    INT       { $$ = Type::integer; }
  | LONG LONG { $$ = Type::integer; }
  | DOUBLE    { $$ = Type::real; }
  | BOOL      { $$ = Type::boolean; }
  ;

output:
    arithmetic    { $$ = std::move($1); }
  | output_string { $$ = std::move($1); }
  ;

output_string:
    STRING                { $$ = std::move($1); }
  | '(' output_string ')' { $$ = std::move($2); }
  ;

stream:
    COUT
  | STD QUALIFIER COUT
  ;

endline:
    ENDL
  | STD QUALIFIER ENDL
  ;

precision:
    IDENTIFIER '(' INTEGER ')' {
        if ($1 != "setprecision") {
            throw TranslationError(ErrorKind::syntax, @1.begin.line, "se esperaba setprecision");
        }
        $$ = std::move($3);
    }
  ;

expression:
    arithmetic { $$ = std::move($1); }
  | expression '<' expression { $$ = translation.binary(Binary::less, std::move($1), std::move($3)); }
  | expression '>' expression { $$ = translation.binary(Binary::greater, std::move($1), std::move($3)); }
  | expression LE expression  { $$ = translation.binary(Binary::less_equal, std::move($1), std::move($3)); }
  | expression GE expression  { $$ = translation.binary(Binary::greater_equal, std::move($1), std::move($3)); }
  | expression EQ expression  { $$ = translation.binary(Binary::equal, std::move($1), std::move($3)); }
  | expression NE expression  { $$ = translation.binary(Binary::not_equal, std::move($1), std::move($3)); }
  | expression AND expression { $$ = translation.binary(Binary::logical_and, std::move($1), std::move($3)); }
  | expression OR expression  { $$ = translation.binary(Binary::logical_or, std::move($1), std::move($3)); }
  ;

arithmetic:
    INTEGER   { $$ = integer_literal($1, @1.begin.line); }
  | REAL      { $$ = real_literal(std::move($1), @1.begin.line); }
  | TRUE      { $$ = boolean_literal(true); }
  | FALSE     { $$ = boolean_literal(false); }
  | IDENTIFIER { $$ = translation.variable($1, @1.begin.line); }
  | '(' expression ')' { $$ = std::move($2); }
  | FACTORIAL '(' expression ')' { $$ = translation.factorial(std::move($3), @3.begin.line); }
  | '-' arithmetic %prec UMINUS { $$ = translation.negate(std::move($2)); }
  | '!' arithmetic { $$ = translation.logical_not(std::move($2)); }
  | arithmetic '+' arithmetic { $$ = translation.binary(Binary::add, std::move($1), std::move($3)); }
  | arithmetic '-' arithmetic { $$ = translation.binary(Binary::subtract, std::move($1), std::move($3)); }
  | arithmetic '*' arithmetic { $$ = translation.binary(Binary::multiply, std::move($1), std::move($3)); }
  | arithmetic '/' arithmetic { $$ = translation.binary(Binary::divide, std::move($1), std::move($3)); }
  ;

%%

void cpp2py::Parser::report_syntax_error(const context& issue) const {
    const auto token = issue.token();
    std::string message = token == symbol_kind::S_YYEOF
        ? "fin de entrada inesperado"
        : "símbolo inesperado " + std::string(symbol_name(token));
    symbol_kind_type expected[4];
    const auto count = issue.expected_tokens(expected, 4);
    for (int i = 0; i < count; ++i) {
        message += i == 0 ? "; se esperaba " : " o ";
        message += symbol_name(expected[i]);
    }
    throw TranslationError(ErrorKind::syntax, issue.location().begin.line, message);
}

void cpp2py::Parser::error(const location_type& location, const std::string& message) {
    throw TranslationError(ErrorKind::syntax, location.begin.line, message);
}
