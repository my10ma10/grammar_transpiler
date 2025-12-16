#pragma once
#include <vector>
#include <string>

#include "scanner.hpp"
#include "exceptions.hpp"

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

class Parser {
private:
    std::vector<Token> tokens_;
    size_t pos_;


public:
    Parser(const std::vector<Token>& tokens);
    
    void parse();

private:
    const Token& current() const;
    bool check(TokenType type) const;
    void match(TokenType type);

    void for_loop();
    void brace_expr();
    void init_expr();
    void assignment_tail();
    void assignment();
    void operand();
    void cond_expr();
    void simple_cond();
    void incr_decr_expr();
    void incr_decr_operator();
    void print_expr();
    void print_tail();
};