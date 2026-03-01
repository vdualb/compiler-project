#pragma once

#include "ICodeVisitor.hh"
#include "INode.hh"
#include "Node.hh"
#include "Symtable.hh"
#include "location.hh"
#include <string>

inline std::string
op_to_string(OpType type) {
    switch (type) {
        case OpType::ADD: return "+";
        case OpType::SUB: return "-";
        case OpType::MUL: return "*";
        case OpType::DIV: return "/";
        default: std::abort();
    }
}

inline std::string
loc_to_string(const yy::location& loc) {
    return std::to_string(loc.begin.line) + ":" + std::to_string(loc.begin.column);
}

inline std::string
highlight_span(
    const std::string& filename_,
    const std::string& source,
    const yy::location& loc
) {
    auto l0 = loc.begin.line;
    auto l1 = loc.end.line;
    
    auto c0 = loc.begin.column;
    auto c1 = loc.end.column;
    
    size_t pos0 = 0;
    for (int i = 0; i < l0-1; i++) {
        pos0 = source.find('\n', pos0);
        pos0 += 1;
    }
    
    size_t pos1 = pos0;
    for (int i = 0; i < l1-l0; i++) {
        pos1 = source.find('\n', pos1);
        pos1 += 1;
    }
    
    std::string file_location = std::to_string(loc.begin.line); 
    
    std::string result;
    for (int i = 0; i < pos1 - pos0 + 1; i++) {
        // source:
        size_t line_pos = source.find('\n', pos0 + i);
        std::string line = source.substr(pos0 + i, line_pos - pos0 - i + 1);
        result += file_location + " | " + line;
        
        // highlight:
        for (int j = 0; j < file_location.length(); j++) {
            result += ' ';
        }
        result += " | ";
        for (int j = 1; j <= line.length(); j++) {
            if (j >= c0 && j < c1) {
                result += '~';
            } else {
                result += ' ';
            }
        }
        result += '\n';
        
    }
    return result;
}

struct CCodeEmitter : public ICodeVisitor {
    
    CCodeEmitter(std::string file_name, std::string source)
        : file_name_(file_name), source_(std::move(source)) {}
    
    std::string get_result() {
        return result_;
    }
    
    void visit(ProgramNode* node) override {
        result_ += "#include <stdio.h>\n";
        result_ += "\n";
        result_ += "int main() {\n";
        for (auto&& stmt : st_) {
            result_ += "    " + stmt + "\n";
        }
        result_ += "}\n";
    }
    
    void visit(PrintNode* node) override {
        auto rhs = st_.back(); st_.pop_back();
        
        st_.push_back("printf(\"%d\\n\", " + rhs + ");");
    } 
    
    void visit(InitNode* node) override {
        auto ident = node->lhs;
        auto rhs = st_.back(); st_.pop_back();
        
        auto res = sym_table_.try_add(
            std::make_unique<Variable>(
                std::make_shared<SimpleType>(SimpleDataTypeEn::INT),
                ident
            )
        );
        if (!res) {
            std::cerr << file_name_ << ":" << loc_to_string(node->loc) << ": error: variable «" + ident + "» was already defined\n";
            std::cerr << highlight_span(file_name_, source_, node->loc);
        }
        
        st_.push_back("int " + ident + " = " + rhs + ";");
    }
    
    void visit(IdentNode* node) override {
        auto ident = node->value;
        auto res = sym_table_.try_resolve(ident);
        if (!res) {
            std::cerr << file_name_ << ":" << loc_to_string(node->loc) << ": error: variable «" + ident + "» wasn't defined\n";
            std::cerr << highlight_span(file_name_, source_, node->loc);
        }
        st_.push_back(ident);
    }
    
    void visit(IntNode* node) override {
        st_.push_back(std::to_string(node->value));
    }
    
    void visit(OpNode* node) override {
        auto op = op_to_string(node->type);
        auto rhs = st_.back(); st_.pop_back();
        auto lhs = st_.back(); st_.pop_back();
        st_.push_back("(" + lhs + op + rhs + ")");
    }
    
    ~CCodeEmitter() override {}
    
private:
    SymTable sym_table_;
    std::vector<std::string> st_;
    std::string result_;
    
    std::string file_name_;
    std::string source_;
};