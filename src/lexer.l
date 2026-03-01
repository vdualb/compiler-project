/*
Derived from: https://github.com/tilir/cpp-graduate/tree/master/07-parsers/advgrammar
Licensed after GNU GPL v3
*/

%option c++

%option yyclass="yy::MyLexer"
%option debug

%{
#include "parser.hh"
#include "MyLexer.hh"

// Override yyterminate to return END token instead of 0
#undef yyterminate
#define yyterminate() return yy::parser::token_kind_type::END

// Change lexer function return type and arguments
#undef YY_DECL
#define YY_DECL \
    yy::parser::token_kind_type \
    yy::MyLexer::lex ( \
        yy::parser::semantic_type& lval, \
        yy::location& lloc \
    )

// YY_USER_ACTION runs right before individual token handling code
#define YY_USER_ACTION \
    lloc.step(); \
    for(int i = 0; yytext[i] != '\0'; i++) { \
        if(yytext[i] == '\n') { \
            lloc.lines(); \
        } else { \
            lloc.columns(); \
        } \
    }
%}

WS          [ \t\n]+
IDENT       [[:alpha:]][[:alpha:][:digit:]]*
/* IDENT       [a-z]+ */
NUMBER      [[:digit:]]+

%% // YY_DECL
 
{WS}        { }
"print"     {
                return yy::parser::token_kind_type::KEYWORD_PRINT;
            }
"var"       return yy::parser::token_kind_type::KEYWORD_VAR;
";"         return yy::parser::token_kind_type::SCOLON;
"="         return yy::parser::token_kind_type::EQUAL;
"+"         return yy::parser::token_kind_type::PLUS;
"-"         return yy::parser::token_kind_type::DASH;
"/"         return yy::parser::token_kind_type::SLASH;
"*"         return yy::parser::token_kind_type::STAR;
{IDENT}     {
            lval.emplace<std::string>(yytext);
            return yy::parser::token_kind_type::IDENT;
            }
{NUMBER}    {
            lval.emplace<int>(std::stoi(yytext));
            return yy::parser::token_kind_type::NUMBER;
            }
"//".*      { }
.           return yy::parser::token_kind_type::ERR;

%%
