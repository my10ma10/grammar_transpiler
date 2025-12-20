#include "ast.hpp"

#include <iostream>
#include <stdexcept>

Node::~Node() = default;

Expr::~Expr() = default;

Stmt::~Stmt() = default;

std::variant<int, std::string> VariableExpr::evaluate(SymbolTable& symbol) const {
    auto it = symbol.table.find(name);
    if (it == symbol.table.end()) {
        throw SemanticError("Переменная '" + name + "' не инициализирована");
    }
    return it->second;
}

std::variant<int, std::string> CompareExpr::evaluate(SymbolTable& symbol) const {
    int l = std::get<int>(left->evaluate(symbol));
    int r = std::get<int>(right->evaluate(symbol));
    
    if (op == "<") {
        return static_cast<int>(l < r);
    }
    throw ParserError("Неизвестный бинарный оператор");
}

void AssignStmt::execute(SymbolTable& symbol) const {
    int v = std::get<int>(expr->evaluate(symbol));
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
    auto v = expr->evaluate(symbol);
    
    auto printV = [] (const auto& v) { std::cout << v << " ";};
    std::visit(printV, v);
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
        return std::get<int>(cond->evaluate(symbol)) != 0;
    };

    while (cond_result()) {
        if (body) 
            body->execute(symbol);
        if (incr) 
            incr->execute(symbol);
    }
}
