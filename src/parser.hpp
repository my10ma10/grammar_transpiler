#pragma once
#include <vector>
#include <string>
#include <unordered_map>
#include <memory>

#include "scanner.hpp"
#include "exceptions.hpp"
#include "ast.hpp"

/* Парсер/распознаватель(синтаксический анализатор):
рекурсивный нисходящий предикативный распознаватель, 
принимающий поток токенов и разбирающий его в соответствии
с заданной грамматикой. Каждому нетерминалу вашей 
грамматики должна соответствовать отдельная функция разбора. 
*/

/* Грамматика:
1) <for_loop> ::= for <brace_expr> <for_loop> 'print(' <print_expr> ')'
2) <for_loop> ::= ε

3) <brace_expr> ::= '(' <init_expr> ';' <cond_expr> ';' <incr_decr_expr> ')'

4) <init_expr> ::= <assignment> <assignment_tail>
5) <init_expr> ::= ε

6) <assignment_tail> ::= ',' <assignment> <assignment_tail>
7) <assignment_tail> ::= ε

8) <assignment> ::= V '=' <operand>

9) <operand> ::= V
10) <operand> ::= N

11) <cond_expr> ::= <simple_cond>
12) <cond_expr> ::= ε

13) <simple_cond> ::= <operand> '<' <operand>

14) <incr_decr_expr> ::= V <incr_decr_operator>
15) <incr_decr_expr> ::= ε

16) <incr_decr_operator> ::= ++
17) <incr_decr_operator> ::= --

18) <print_expr> ::= V <print_tail>
19) <print_expr> ::= N

20) <print_tail> ::= <incr_decr_operator>
21) <print_tail> ::= ε
*/


class SemanticParser {
private:
    std::vector<Token> tokens_;
    size_t pos_;
    SymbolTable symbols_; 

public:
    SemanticParser(const std::vector<Token>& tokens);

    std::unique_ptr<Stmt> parse();

    void printVariables() const;

private:
    const Token& current() const;
    bool check(TokenType type) const;
    void match(TokenType type);

    int getVariable(const std::string& name);
    void setVariable(const std::string& name, int value);

    std::unique_ptr<Stmt> forLoop();
    std::unique_ptr<Stmt> forLoopImpl();

    void braceExpr(
        std::unique_ptr<Stmt>& init,
        std::unique_ptr<Expr>& cond,
        std::unique_ptr<Stmt>& incr
    );

    std::unique_ptr<Stmt> initExpr();

    void assignmentTail(std::vector<std::unique_ptr<Stmt>>& assignments);
    std::unique_ptr<AssignStmt> assignment();
    std::unique_ptr<Expr> operand();

    std::unique_ptr<Expr> condExpr();
    std::unique_ptr<Expr> simpleCond();

    std::unique_ptr<Stmt> incrDecrExpr();
    IncDecType incrDecrOperator();

    std::unique_ptr<Stmt> printExpr();
    void printTail(const std::string& varName);
};