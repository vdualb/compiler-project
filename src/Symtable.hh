#pragma once

#include <string>
#include <map>

#include "Typing.hh"

class SymTable {
public:
    
    bool try_add(SymbolPtr sym) {
        auto r = symbols_.contains(sym->ident);
        // auto r = std::find(symbols_.begin(), symbols_.end(), sym->ident);
        if (r) {
            return false;
        }
        symbols_[sym->ident] = std::move(sym);
        return true;
    }
    
    bool try_resolve(std::string& ident) {
        return symbols_.contains(ident);
    }
    
private:
    std::map<std::string, SymbolPtr> symbols_; 
};