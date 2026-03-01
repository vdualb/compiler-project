#pragma once

#include "INode.hh"
#include <memory>
#include <vector>

#include "ICodeVisitor.hh"
#include "location.hh"

struct ProgramNode : public INode {
    std::vector<NodePtr> stmts;
    
    ProgramNode(yy::location loc, std::vector<NodePtr> stmts)
        : INode(loc), stmts(std::move(stmts)) {}
    
    void accept(ICodeVisitor& visitor) override {
        for (auto&& s : stmts) {
            s->accept(visitor);
        }
        visitor.visit(this);
    }
};

struct OpNode : public INode {
    OpType type;
    NodePtr lhs;
    NodePtr rhs;
    OpNode(yy::location loc, OpType type, NodePtr lhs, NodePtr rhs)
        : INode(loc), type(type), lhs(std::move(lhs)), rhs(std::move(rhs)) {}
    
    void accept(ICodeVisitor& visitor) override {
        lhs->accept(visitor);
        rhs->accept(visitor);
        visitor.visit(this);
    }
};

struct PrintNode : public INode {
    NodePtr val;
    PrintNode(yy::location loc, NodePtr val)
        : INode(loc), val(std::move(val)) {}
        
    void accept(ICodeVisitor& visitor) override {
        val->accept(visitor);
        visitor.visit(this);
    }
};

struct InitNode : public INode {
    std::string lhs;
    NodePtr rhs;
    InitNode(yy::location loc, std::string lhs, NodePtr rhs)
        : INode(loc), lhs(lhs), rhs(std::move(rhs)) {}
    
    void accept(ICodeVisitor& visitor) override {
        rhs->accept(visitor);
        visitor.visit(this);
    }
};

struct IntNode : public INode {
    int value;
    IntNode(yy::location loc, int value)
        : INode(loc), value(value) {}
    
    void accept(ICodeVisitor& visitor) override {
        visitor.visit(this);
    }
};

struct IdentNode : public INode {
    std::string value;
    IdentNode(yy::location loc, std::string value)
        : INode(loc), value(std::move(value)) {}
    
    void accept(ICodeVisitor& visitor) override {
        visitor.visit(this);
    }
};
