#pragma once

#include "ast.hpp"
#include "symbol_table.hpp"
#include "exceptions.hpp"
#include "parser.hpp"


class Interpreter {
    SymbolTable symbolTable_;

public:
    
public:
    Interpreter() = default;
    
    void execute(Stmt* program);
    
    void printSymbolTable() const;
    
    std::optional<int> getVariable(const std::string& name) const;
    
    void clearSymbolTable() {
        symbolTable_.table.clear();
    }
};