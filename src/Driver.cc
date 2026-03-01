// Derived from: https://github.com/tilir/cpp-graduate/tree/master/07-parsers/advgrammar
// Licensed after GNU GPL v3

#include "Driver.hh"

int yyFlexLexer::yywrap() { return 1; }