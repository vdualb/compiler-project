// Derived from: https://github.com/tilir/cpp-graduate/tree/master/07-parsers/advgrammar
// Licensed after GNU GPL v3

%language "c++"
%require "3.6"

%skeleton "lalr1.cc"
%defines
%define api.value.type variant
/*  */
%param {yy::NumDriver& driver}
/* Stream to print errors */
%parse-param { std::ostream& err_out }

%locations
%define parse.error verbose
%verbose
%define parse.trace

%code requires
{
#include <algorithm>
#include <string>
#include <vector>
#include "INode.hh"

// forward decl of argument to parser
namespace yy {
    class NumDriver;
    class MyLexer;
}

} /* %code requires */

%code
{
#include "Driver.hh"
#include "MyLexer.hh"

namespace yy {

// yylval and lloc has to be pointers and not references,
// because parser passes them this way
parser::token_type yylex(
    parser::semantic_type* yylval,
    location* lloc,
    NumDriver& driver
);

} // namespace yy

} /* %code */

%token
  EQUAL         "="
  DASH          "-"
  PLUS          "+"
  STAR          "*"
  SLASH         "/"
  SCOLON        ";"
  KEYWORD_VAR   "var"
  KEYWORD_PRINT "print"
  END 0         /* Specified a number to replace the predefined token */
  ERR
;

%token <int> NUMBER
%token <std::string> IDENT

%nterm <std::vector<NodePtr>> stmt_list
%nterm <NodePtr> stmt
%nterm <NodePtr> init_stmt
%nterm <NodePtr> print_stmt
%nterm <NodePtr> expr

%left "+" "-"
%left "*" "/"

%start program

%%

program: stmt_list              {
    // reverse the order of stmt_list
    auto it0 = std::make_move_iterator($1.rbegin());
    auto it1 = std::make_move_iterator($1.rend());
    std::vector<NodePtr> reversed(it0, it1);
    
    driver.set_ast(make_program_node(@$, std::move(reversed))); 
    }
;

stmt_list: stmt stmt_list       { $$ = std::move($2); $$.push_back(std::move($1)); }
    | stmt                      { $$.push_back(std::move($1)); }
;

stmt: print_stmt                    { $$ = std::move($1); }
    | init_stmt                     { $$ = std::move($1); }
;

init_stmt: KEYWORD_VAR IDENT EQUAL expr SCOLON { $$ = make_init_node(@$, $2, std::move($4)); }
;

print_stmt: KEYWORD_PRINT expr SCOLON  { $$ = make_print_node(@$, std::move($2)); }
;

expr: NUMBER                { $$ = make_int_node(@$, $1); }
    | IDENT                 { $$ = make_ident_node(@$, $1); }
    | expr PLUS expr        { $$ = make_op_node(@$, OpType::ADD, std::move($1), std::move($3)); }
    | expr DASH expr        { $$ = make_op_node(@$, OpType::SUB, std::move($1), std::move($3)); }
    | expr STAR expr        { $$ = make_op_node(@$, OpType::MUL, std::move($1), std::move($3)); }
    | expr SLASH expr       { $$ = make_op_node(@$, OpType::DIV, std::move($1), std::move($3)); }
;

%%

namespace yy {

parser::token_type yylex(
    parser::semantic_type* yylval,
    location* lloc,
    NumDriver& driver
) {
   return driver.yylex(*yylval, *lloc);
}

void
parser::error(
    const location_type& loc,
    const std::string& msg
) {
    err_out << loc << " | " << msg << std::endl;
}

} // namespace yy