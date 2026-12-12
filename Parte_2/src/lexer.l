%option noyywrap nodefault noinput nounput
%x COMMENT LINE_COMMENT DIRECTIVE

%{
#include "parser.hpp"
#include <unordered_set>

#define YY_DECL int yylex(cpp2py::Parser::semantic_type* value, \
                          cpp2py::Parser::location_type* location, cpp2py::Translation& translation)
#define YY_USER_ACTION location->begin.line = location->end.line = translation.line;

using Token = cpp2py::Parser::token;
using cpp2py::ErrorKind;
using cpp2py::Expression;
using cpp2py::TranslationError;

static bool outside_subset(std::string_view word) {
    static const std::unordered_set<std::string_view> reserved{
        "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor",
        "break", "case", "catch", "char", "char16_t", "char32_t", "class", "compl",
        "const", "constexpr", "const_cast", "continue", "decltype", "default",
        "delete", "do", "dynamic_cast", "enum", "explicit", "export", "extern",
        "float", "for", "friend", "goto", "inline", "mutable", "new", "noexcept",
        "not", "not_eq", "nullptr", "operator", "or", "or_eq", "private",
        "protected", "public", "register", "reinterpret_cast", "short", "signed",
        "sizeof", "static", "static_assert", "static_cast", "struct", "switch",
        "template", "this", "thread_local", "throw", "try", "typedef", "typeid",
        "typename", "union", "unsigned", "virtual", "void", "volatile", "wchar_t",
        "xor", "xor_eq",
    };
    return reserved.count(word) != 0;
}
%}

EOL        (\r\n|\n|\r)
EXP        [eE][+-]?[0-9]+
REAL       (([0-9]+\.[0-9]*|\.[0-9]+){EXP}?|[0-9]+{EXP})
INTEGER    [0-9]+(LL|ll)?
ID         [A-Za-z_][A-Za-z0-9_]*
STR_CHAR   ([^"\\\r\n]|\\[^\r\n])

%%

^\xEF\xBB\xBF          {
                          if (translation.line != 1) {
                              throw TranslationError(ErrorKind::lexical, translation.line, "BOM fuera del inicio");
                          }
                          yy_set_bol(1);
                       }
^[ \t]*"#"            { BEGIN(DIRECTIVE); }
<DIRECTIVE,LINE_COMMENT>\\{EOL} { ++translation.line; yy_set_bol(1); }
<DIRECTIVE,LINE_COMMENT>{EOL}   { ++translation.line; yy_set_bol(1); BEGIN(INITIAL); }
<DIRECTIVE,LINE_COMMENT>[^\\\r\n]+ {}
<DIRECTIVE,LINE_COMMENT>\\     {}
[ \t\f\v]+             {}
{EOL}                  { ++translation.line; yy_set_bol(1); }
"//"                   { BEGIN(LINE_COMMENT); }
"/*"                   { translation.comment_line = translation.line; BEGIN(COMMENT); }
<COMMENT>"*/"          { BEGIN(INITIAL); }
<COMMENT>{EOL}         { ++translation.line; yy_set_bol(1); }
<COMMENT>[^*\r\n]+     {}
<COMMENT>"*"           {}
<COMMENT><<EOF>>       {
                          throw TranslationError(ErrorKind::lexical, translation.comment_line,
                                                 "comentario de bloque sin cerrar");
                       }

"int"                  { return Token::INT; }
"long"                 { return Token::LONG; }
"double"               { return Token::DOUBLE; }
"bool"                 { return Token::BOOL; }
"main"                 { return Token::MAIN; }
"using"                { return Token::USING; }
"namespace"            { return Token::NAMESPACE; }
"std"                  { return Token::STD; }
"return"               { return Token::RETURN; }
"if"                   { return Token::IF; }
"else"                 { return Token::ELSE; }
"while"                { return Token::WHILE; }
"cout"                 { return Token::COUT; }
"endl"                 { return Token::ENDL; }
"true"                 { return Token::TRUE; }
"false"                { return Token::FALSE; }
"factorial"            { return Token::FACTORIAL; }
"<<"                   { return Token::OUT; }
"::"                   { return Token::QUALIFIER; }
"<="                   { return Token::LE; }
">="                   { return Token::GE; }
"=="                   { return Token::EQ; }
"!="                   { return Token::NE; }
"&&"                   { return Token::AND; }
"||"                   { return Token::OR; }
"++"|"--"              {
                          throw TranslationError(ErrorKind::lexical, translation.line,
                                                 "operador fuera del subconjunto");
                       }
[-+*/<>!=(){};]        { return yytext[0]; }

{REAL}                 { value->emplace<std::string>(yytext, yyleng); return Token::REAL; }
{INTEGER}              { value->emplace<std::string>(yytext, yyleng); return Token::INTEGER; }
({REAL}|[0-9]+){ID}    {
                          throw TranslationError(ErrorKind::lexical, translation.line, "literal numérico inválido");
                       }
{ID}                   {
                          const std::string_view word(yytext, static_cast<std::size_t>(yyleng));
                          if (outside_subset(word)) {
                              throw TranslationError(ErrorKind::lexical, translation.line,
                                                     "palabra fuera del subconjunto: '" + std::string(word) + "'");
                          }
                          value->emplace<std::string>(word);
                          return Token::IDENTIFIER;
                       }
\"{STR_CHAR}*\"        {
                          value->emplace<Expression>(cpp2py::string_literal(
                              std::string_view(yytext, static_cast<std::size_t>(yyleng)), translation.line));
                          return Token::STRING;
                       }
\"{STR_CHAR}*\\?       {
                          throw TranslationError(ErrorKind::lexical, translation.line, "cadena sin cerrar");
                       }
.                      {
                          throw TranslationError(ErrorKind::lexical, translation.line, "carácter no reconocido");
                       }
<INITIAL,DIRECTIVE,LINE_COMMENT><<EOF>> {
                          location->begin.line = location->end.line = translation.line;
                          return 0;
                       }

%%
