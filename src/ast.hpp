#pragma once
#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <optional>
#include <variant>

#include "symbol_table.hpp"
#include "exceptions.hpp"

struct Node {
    virtual ~Node();
};

struct Expr : Node {
    virtual std::variant<int, std::string> evaluate(SymbolTable& symbol) const = 0;
    virtual ~Expr();
};

struct Stmt : Node {
    virtual void execute(SymbolTable& symbol) const = 0;
    virtual ~Stmt();
};

struct EmptyExpr : Expr {
    EmptyExpr() = default;
    std::variant<int, std::string> evaluate(SymbolTable&) const override { return ""; }
};

struct NumberExpr : Expr {
    int value;

    NumberExpr(int v) : value(v) {}
    std::variant<int, std::string> evaluate(SymbolTable&) const override { return value; }
};

struct VariableExpr : Expr {
    std::string name;

    VariableExpr(std::string n) : name(std::move(n)) {}
    std::variant<int, std::string> evaluate(SymbolTable& symbol) const override;
};


struct CompareExpr : Expr {
    std::string op;
    std::unique_ptr<Expr> left;
    std::unique_ptr<Expr> right;

    CompareExpr(const std::string& o,
               std::unique_ptr<Expr> l,
               std::unique_ptr<Expr> r)
        : op(o), left(std::move(l)), right(std::move(r)) {}

    std::variant<int, std::string> evaluate(SymbolTable& symbol) const override;
};



struct AssignStmt : Stmt {
    std::string name;
    std::unique_ptr<Expr> expr;

    AssignStmt(std::string n, std::unique_ptr<Expr> e)
        : name(std::move(n)), expr(std::move(e)) {}

    void execute(SymbolTable& symbol) const override;
};

enum class IncDecType { 
    Inc = 0, 
    Dec 
};

struct IncDecStmt : Stmt {
    std::string name;
    IncDecType kind;

    IncDecStmt(std::string n, IncDecType k) : name(std::move(n)), kind(k) {}
    void execute(SymbolTable& symbol) const override;
};

struct PrintStmt : Stmt {
    std::unique_ptr<Expr> expr;

    PrintStmt(std::unique_ptr<Expr> e) : expr(std::move(e)) {}
    void execute(SymbolTable& symbol) const override;
};

struct BlockStmt : Stmt {
    std::vector<std::unique_ptr<Stmt>> stmts;
    
    BlockStmt() = default;
    void execute(SymbolTable& symbol) const override;
};

struct ForStmt : Stmt {
    std::unique_ptr<Stmt> init;
    std::unique_ptr<Expr> cond;
    std::unique_ptr<Stmt> incr;
    std::unique_ptr<Stmt> body;

    ForStmt(std::unique_ptr<Stmt> i,
            std::unique_ptr<Expr> c,
            std::unique_ptr<Stmt> in,
            std::unique_ptr<Stmt> b)
        : init(std::move(i)), cond(std::move(c)), incr(std::move(in)), body(std::move(b)) {}

    void execute(SymbolTable& symbol) const override;
};

