%option noyywrap nodefault noinput nounput
%x LEADING

%{
#include "parser.hpp"
#include <unordered_set>

#define YY_DECL static int read_token(py2cpp::Parser::semantic_type* value, \
                                       py2cpp::Parser::location_type* location, py2cpp::Layout& layout)
#define YY_USER_INIT BEGIN(LEADING);
#define YY_USER_ACTION location->begin.line = location->end.line = layout.line;

using Token = py2cpp::Parser::token;
using py2cpp::ErrorKind;
using py2cpp::Expression;
using py2cpp::TranslationError;
%}

EOL       (\r\n|\n|\r)
DIGITS    [0-9](_?[0-9])*
EXP       [eE][+-]?{DIGITS}
REAL      (({DIGITS}\.({DIGITS})?|\.{DIGITS}){EXP}?|{DIGITS}{EXP})
INTEGER   (0(_?0)*|[1-9](_?[0-9])*|0[bB](_?[01])+|0[oO](_?[0-7])+|0[xX](_?[0-9a-fA-F])+)
ID        [A-Za-z_][A-Za-z0-9_]*
DCHAR     ([^"\\\r\n]|\\[^\r\n])
SCHAR     ([^'\\\r\n]|\\[^\r\n])

%%

<LEADING>^\xEF\xBB\xBF {
                         if (layout.line != 1) {
                             throw TranslationError(ErrorKind::lexical, layout.line, "BOM fuera del inicio");
                         }
                      }
<LEADING>[ \t\f]+    { layout.leading(std::string_view(yytext, static_cast<std::size_t>(yyleng))); }
<LEADING>#[^\r\n]*   {}
<LEADING>{EOL}       {
                         if (layout.newline()) return Token::NEWLINE;
                      }
<LEADING>[^ \t\f\r\n#] {
                         const int changes = layout.begin_content();
                         BEGIN(INITIAL);
                         yyless(0);
                         if (changes > 0) return Token::INDENT;
                         if (changes < 0) {
                             layout.pending_dedents = -changes - 1;
                             return Token::DEDENT;
                         }
                      }

[ \t\f]+             {}
#[^\r\n]*            {}
\\{EOL}              { layout.explicit_continuation(); BEGIN(LEADING); }
{EOL}                 {
                         BEGIN(LEADING);
                         if (layout.newline()) return Token::NEWLINE;
                      }

"if"                  { return Token::IF; }
"elif"                { return Token::ELIF; }
"else"                { return Token::ELSE; }
"while"               { return Token::WHILE; }
"pass"                { return Token::PASS; }
"from"                { return Token::FROM; }
"import"              { return Token::IMPORT; }
"print"               { return Token::PRINT; }
"factorial"           { return Token::FACTORIAL; }
"True"                { return Token::TRUE; }
"False"               { return Token::FALSE; }
"or"                  { return Token::OR; }
"and"                 { return Token::AND; }
"not"                 { return Token::NOT; }
"//"                  { return Token::FLOOR; }
"<="                  { return Token::LE; }
">="                  { return Token::GE; }
"=="                  { return Token::EQ; }
"!="                  { return Token::NE; }
"("                   { layout.open_parenthesis(); return '('; }
")"                   { layout.close_parenthesis(); return ')'; }
[-+*/<>:=,]           { return yytext[0]; }

{REAL}                { value->emplace<std::string>(yytext, yyleng); return Token::REAL; }
{INTEGER}             { value->emplace<std::string>(yytext, yyleng); return Token::INTEGER; }
(({REAL}|{DIGITS}){ID}|[0-9][0-9_]*) {
                         throw TranslationError(ErrorKind::lexical, layout.line, "literal numérico inválido");
                      }
{ID}                  {
                         static const std::unordered_set<std::string_view> reserved{
                             "None", "__debug__", "as", "assert", "async", "await", "break",
                             "class", "continue", "def", "del", "except", "finally", "for",
                             "global", "in", "is", "lambda", "nonlocal", "raise", "return",
                             "try", "with", "yield",
                         };
                         const std::string_view word(yytext, static_cast<std::size_t>(yyleng));
                         if (reserved.count(word)) {
                             throw TranslationError(ErrorKind::lexical, layout.line,
                                                    "palabra fuera del subconjunto: '" + std::string(word) + "'");
                         }
                         value->emplace<std::string>(word);
                         return Token::ID;
                      }
\"{DCHAR}*\"|\'{SCHAR}*\' {
                         value->emplace<Expression>(py2cpp::parse_string(
                             std::string_view(yytext, static_cast<std::size_t>(yyleng)), layout.line));
                         return Token::STRING;
                      }
\"{DCHAR}*\\?|\'{SCHAR}*\\? {
                         throw TranslationError(ErrorKind::lexical, layout.line, "cadena sin cerrar");
                      }
.                     {
                         throw TranslationError(ErrorKind::lexical, layout.line, "carácter no reconocido");
                      }

<INITIAL,LEADING><<EOF>> {
                         location->begin.line = location->end.line = layout.line;
                         if (layout.last_newline()) return Token::NEWLINE;
                         if (layout.close_indent()) return Token::DEDENT;
                         return 0;
                      }

%%

int yylex(py2cpp::Parser::semantic_type* value, py2cpp::Parser::location_type* location,
          py2cpp::Layout& layout) {
    if (layout.pending_dedents > 0) {
        --layout.pending_dedents;
        location->begin.line = location->end.line = layout.line;
        return Token::DEDENT;
    }
    return read_token(value, location, layout);
}
