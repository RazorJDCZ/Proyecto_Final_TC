%option noyywrap nodefault noinput nounput

%{
#include "parser.hpp"

#define YY_DECL int yylex(calc::Parser::semantic_type* value, \
                          calc::Parser::location_type* location, Calculator& calculator)
#define YY_USER_ACTION location->begin.line = location->end.line = calculator.line; \
                       calculator.line_has_input = true;

using Token = calc::Parser::token;
%}

%%

[ \t]+           { /* Separadores dentro de una expresión. */ }
\r\n|\r|\n        {
                    ++calculator.line;
                    calculator.line_has_input = false;
                    return Token::NEWLINE;
                 }
[0-9A-Za-z_]+    {
                    auto number = calculator.read_number(
                        std::string_view(yytext, static_cast<std::size_t>(yyleng)));
                    if (!number) {
                        return Token::INVALID;
                    }
                    value->emplace<Natural>(std::move(*number));
                    return Token::NUMBER;
                 }
[-+*/!()]        { return yytext[0]; }
.                {
                    calculator.note_error("carácter no reconocido");
                    return Token::INVALID;
                 }
<<EOF>>          {
                    if (calculator.line_has_input) {
                        location->begin.line = location->end.line = calculator.line;
                        calculator.line_has_input = false;
                        return Token::NEWLINE;
                    }
                    return 0;
                 }

%%
