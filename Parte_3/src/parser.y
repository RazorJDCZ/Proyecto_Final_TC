%require "3.8"
%skeleton "lalr1.cc"
%define api.namespace {py2cpp}
%define api.parser.class {Parser}
%define api.value.type variant
%define parse.error custom
%define parse.lac full
%locations
%parse-param { Translation& translation }
%param { Layout& layout }

%code requires {
    #include "translation.hpp"
    #include "layout.hpp"
}

%code provides {
    int yylex(py2cpp::Parser::semantic_type* value, py2cpp::Parser::location_type* location,
              py2cpp::Layout& layout);
}

%token NEWLINE "fin de línea" INDENT "INDENT" DEDENT "DEDENT"
%token IF "if" ELIF "elif" ELSE "else" WHILE "while" PASS "pass"
%token FROM "from" IMPORT "import" FACTORIAL "factorial" PRINT "print"
%token OR "or" AND "and" NOT "not" FLOOR "//"
%token LE "<=" GE ">=" EQ "==" NE "!="
%token TRUE "True" FALSE "False"
%token <std::string> ID "identificador" INTEGER "literal entero" REAL "literal float"
%token <Expression> STRING "cadena"

%left OR
%left AND
%right NOT
%left '+' '-'
%left '*' '/' FLOOR
%right UMINUS

%type <Statements> statements suite alternatives
%type <Statement> statement simple_statement
%type <Expression> expression arithmetic output output_string
%type <Comparison> comparands
%type <Op> comparator

%%

program:
    optional_import statements { translation.set_program(std::move($2)); }
  ;

optional_import:
    %empty
  | FROM ID IMPORT FACTORIAL NEWLINE { translation.import_factorial($2, @2.begin.line); }
  ;

statements:
    %empty { $$ = {}; }
  | statements statement {
        $1.push_back(std::move($2));
        $$ = std::move($1);
    }
  ;

statement:
    simple_statement NEWLINE { $$ = std::move($1); }
  | IF expression ':' suite alternatives {
        $$ = {Statement::Kind::conditional, condition(std::move($2)), 0, std::move($4), std::move($5)};
    }
  | WHILE expression ':' suite {
        $$ = {Statement::Kind::loop, condition(std::move($2)), 0, std::move($4), {}};
    }
  ;

suite:
    NEWLINE INDENT statements DEDENT { $$ = std::move($3); }
  | simple_statement NEWLINE { $$.push_back(std::move($1)); }
  ;

alternatives:
    %empty { $$ = {}; }
  | ELSE ':' suite { $$ = std::move($3); }
  | ELIF expression ':' suite alternatives {
        $$.push_back({Statement::Kind::conditional, condition(std::move($2)), 0,
                       std::move($4), std::move($5)});
    }
  ;

simple_statement:
    PASS { $$ = {}; }
  | ID '=' expression { $$ = translation.assign(std::move($1), std::move($3), @1.begin.line); }
  | PRINT '(' output ')' {
        $$ = {Statement::Kind::print, checked(std::move($3)), 0, {}, {}};
    }
  | PRINT '(' ID '(' expression ',' STRING ')' ')' {
        $$ = translation.formatted_print($3, std::move($5), $7, @3.begin.line);
    }
  ;

output:
    expression    { $$ = std::move($1); }
  | output_string { $$ = std::move($1); }
  ;

output_string:
    STRING                { $$ = std::move($1); }
  | '(' output_string ')' { $$ = std::move($2); }
  ;

expression:
    comparands { $$ = translation.compare(std::move($1)); }
  | NOT expression            { $$ = translation.logical_not(std::move($2)); }
  | expression AND expression { $$ = translation.binary(Op::logical_and, std::move($1), std::move($3), @2.begin.line); }
  | expression OR expression  { $$ = translation.binary(Op::logical_or, std::move($1), std::move($3), @2.begin.line); }
  ;

comparands:
    arithmetic { $$.operands.push_back(std::move($1)); }
  | comparands comparator arithmetic {
        $1.operators.push_back($2);
        $1.operands.push_back(std::move($3));
        $$ = std::move($1);
    }
  ;

comparator:
    '<' { $$ = Op::less; }
  | LE  { $$ = Op::less_equal; }
  | '>' { $$ = Op::greater; }
  | GE  { $$ = Op::greater_equal; }
  | EQ  { $$ = Op::equal; }
  | NE  { $$ = Op::not_equal; }
  ;

arithmetic:
    INTEGER { $$ = parse_integer($1, @1.begin.line); }
  | REAL    { $$ = parse_real(std::move($1), @1.begin.line); }
  | TRUE    { $$ = parse_boolean(true, @1.begin.line); }
  | FALSE   { $$ = parse_boolean(false, @1.begin.line); }
  | ID      { $$ = translation.variable($1, @1.begin.line); }
  | '(' expression ')' { $$ = std::move($2); }
  | FACTORIAL '(' expression ')' { $$ = translation.factorial(std::move($3), @3.begin.line); }
  | '-' arithmetic %prec UMINUS  { $$ = translation.negate(std::move($2)); }
  | arithmetic '+' arithmetic   { $$ = translation.binary(Op::add, std::move($1), std::move($3), @2.begin.line); }
  | arithmetic '-' arithmetic   { $$ = translation.binary(Op::subtract, std::move($1), std::move($3), @2.begin.line); }
  | arithmetic '*' arithmetic   { $$ = translation.binary(Op::multiply, std::move($1), std::move($3), @2.begin.line); }
  | arithmetic '/' arithmetic   { $$ = translation.binary(Op::divide, std::move($1), std::move($3), @2.begin.line); }
  | arithmetic FLOOR arithmetic { $$ = translation.binary(Op::floor_divide, std::move($1), std::move($3), @2.begin.line); }
  ;

%%

void py2cpp::Parser::report_syntax_error(const context& issue) const {
    const auto token = issue.token();
    const int line = issue.location().begin.line;
    if (token == symbol_kind::S_INDENT || token == symbol_kind::S_DEDENT) {
        throw TranslationError(ErrorKind::indentation, line, "cambio de sangría inesperado");
    }
    std::string message = token == symbol_kind::S_YYEOF
        ? "fin de entrada inesperado"
        : "símbolo inesperado " + std::string(symbol_name(token));
    symbol_kind_type expected[4];
    const auto count = issue.expected_tokens(expected, 4);
    for (int i = 0; i < count; ++i) {
        if (expected[i] == symbol_kind::S_INDENT) {
            throw TranslationError(ErrorKind::indentation, line, "se esperaba un bloque con sangría");
        }
        message += i == 0 ? "; se esperaba " : " o ";
        message += symbol_name(expected[i]);
    }
    throw TranslationError(ErrorKind::syntax, line, message);
}

void py2cpp::Parser::error(const location_type& location, const std::string& message) {
    throw TranslationError(ErrorKind::syntax, location.begin.line, message);
}
