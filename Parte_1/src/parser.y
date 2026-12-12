%require "3.2"
%skeleton "lalr1.cc"
%define api.namespace {calc}
%define api.parser.class {Parser}
%define api.value.type variant
%locations
%param { Calculator& calculator }

%code requires {
    #include "calculator.hpp"
}

%code provides {
    int yylex(calc::Parser::semantic_type* value, calc::Parser::location_type* location,
              Calculator& calculator);
}

%token <Natural> NUMBER
%token NEWLINE INVALID
%type <Natural> expression

%left '+' '-'
%left '*' '/'
%precedence '!'

%%

input:
    %empty
  | input line
  ;

line:
    expression NEWLINE { calculator.write_result(@2.begin.line, $1); }
  | error NEWLINE      { calculator.write_error(@2.begin.line); yyerrok; }
  ;

expression:
    NUMBER                     { $$ = std::move($1); }
  | '(' expression ')'         { $$ = std::move($2); }
  | expression '+' expression  { $$ = $1 + $3; }
  | expression '-' expression  {
        if ($1 < $3) {
            calculator.note_error("resultado negativo");
            YYERROR;
        }
        $$ = std::move($1) - $3;
    }
  | expression '*' expression  { $$ = $1 * $3; }
  | expression '/' expression  {
        if ($3.is_zero()) {
            calculator.note_error("división por cero");
            YYERROR;
        }
        $$ = $1 / $3;
    }
  | expression '!'             { $$ = factorial($1); }
  ;

%%

void calc::Parser::error(const location_type&, const std::string&) {
    calculator.note_error("sintaxis inválida");
}
