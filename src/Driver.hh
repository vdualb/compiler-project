// Derived from: https://github.com/tilir/cpp-graduate/tree/master/07-parsers/advgrammar
// Licensed after GNU GPL v3

#pragma once

#include "parser.hh"
#include <MyLexer.hh>
#include "INode.hh"

namespace yy {

class NumDriver {
    MyLexer* lexer_;
    NodePtr program_node_;

public:
    NumDriver(MyLexer* lex) : lexer_(lex) { }
    
    parser::token_kind_type yylex(
        parser::semantic_type& yylval,
        location& lloc
    ) {
        return lexer_->lex(yylval, lloc);
    }
    
    bool parse() {
        parser parser(*this, std::cerr);
        bool res = parser.parse();
        return !res;
    }
    
    void set_ast(NodePtr v) {
        program_node_ = std::move(v);
    }
    
    NodePtr get_ast() {
        return std::move(program_node_);
    }
};

} // namespace yy