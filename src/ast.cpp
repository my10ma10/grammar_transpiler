#include "ast.hpp"

#include <iostream>
#include <stdexcept>

Node::~Node() = default;

Expr::~Expr() = default;

Stmt::~Stmt() = default;

int VariableExpr::evaluate(SymbolTable& symbol) const {
    auto it = symbol.table.find(name);
    if (it == symbol.table.end()) {
        throw SemanticError("Переменная '" + name + "' не инициализирована");
    }
    return it->second;
}

int CompareExpr::evaluate(SymbolTable& symbol) const {
    int l = left->evaluate(symbol);
    int r = right->evaluate(symbol);
    
    if (op == "<") {
        return static_cast<int>(l < r);
    }
    throw ParserError("Неизвестный бинарный оператор");
}

void AssignStmt::execute(SymbolTable& symbol) const {
    int v = expr->evaluate(symbol);
    symbol.table[name] = v;
}

void IncDecStmt::execute(SymbolTable& symbol) const {
    auto it = symbol.table.find(name);
    if (it == symbol.table.end()) {
        throw SemanticError("Переменная '" + name + "' не инициализирована");
    }
    if (kind == IncDecType::Inc) ++(it->second);
    else --(it->second);
}

void PrintStmt::execute(SymbolTable& symbol) const {
    int v = expr->evaluate(symbol);
    std::cout << v << std::endl;
}

void BlockStmt::execute(SymbolTable& symbol) const {
    for (const auto& s : stmts) {
        s->execute(symbol);
    }
}

void ForStmt::execute(SymbolTable& symbol) const {
    if (init) 
        init->execute(symbol);

    auto cond_result = [&]() -> bool {
        if (!cond) return true;
        return cond->evaluate(symbol) != 0;
    };

    while (cond_result()) {
        if (body) 
            body->execute(symbol);
        if (incr) 
            incr->execute(symbol);
    }
}
