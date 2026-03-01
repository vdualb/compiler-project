#pragma once

struct ProgramNode;
struct PrintNode;
struct InitNode;
struct IntNode;
struct IdentNode;
struct OpNode;

struct ICodeVisitor {
    
    virtual void visit(ProgramNode* node) = 0;
    virtual void visit(PrintNode* node) = 0;
    virtual void visit(InitNode* node) = 0;
    virtual void visit(IntNode* node) = 0;
    virtual void visit(IdentNode* node) = 0;
    virtual void visit(OpNode* node) = 0;
    
    virtual ~ICodeVisitor() {}
};