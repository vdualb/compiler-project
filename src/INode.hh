#pragma once

#include <memory>
#include <string>
#include <vector>

#include "ICodeVisitor.hh"
#include "location.hh"

struct INode {
    yy::location loc;
    
    INode(const yy::location& loc) : loc(loc) {}
    
    virtual void accept(ICodeVisitor& visitor) = 0;
    
    virtual ~INode() {}
};

using NodePtr = std::unique_ptr<INode>;

enum class OpType {
    ADD,
    SUB,
    MUL,
    DIV,
};

NodePtr make_program_node(yy::location loc, std::vector<NodePtr> stmts);
NodePtr make_op_node(yy::location loc, OpType op, NodePtr lhs, NodePtr rhs);
NodePtr make_print_node(yy::location loc, NodePtr val);
NodePtr make_init_node(yy::location loc, std::string lhs, NodePtr rhs);
NodePtr make_int_node(yy::location loc, int val);
NodePtr make_ident_node(yy::location loc, std::string ident);