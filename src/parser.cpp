#include "parser.hpp"

Parser::Parser(const std::vector<Token>& tokens) 
        : tokens_(tokens), pos_(0) {}


void Parser::parse() {
    for_loop();
    
    if (!check(TokenType::END)) {
        throw ParserError("Ожидался конец ввода, получены лишние токены");
    }
    
    std::clog << "Разбор успешно завершён!" << std::endl;
}

const Token& Parser::current() const {
    if (pos_ >= tokens_.size()) {
        throw ParserError("Неожиданный конец ввода");
    }
    return tokens_[pos_];
}

bool Parser::check(TokenType type) const {
    return pos_ < tokens_.size() && current().type == type;
}

void Parser::match(TokenType type) {
    if (!check(type)) {
        throw ParserError("Ожидался токен типа " + 
            std::to_string(static_cast<int>(type)) + 
            ", получен " + 
            std::to_string(static_cast<int>(current().type)));
    }
    pos_++;
}

void Parser::for_loop() {
    if (check(TokenType::FOR)) {
        match(TokenType::FOR);
        brace_expr();
        for_loop();
        match(TokenType::PRINT);
        match(TokenType::LPAREN);
        print_expr();
        match(TokenType::RPAREN);
    }
}

void Parser::brace_expr() {
    match(TokenType::LPAREN);
    init_expr();
    match(TokenType::SEMICOLON);
    cond_expr();
    match(TokenType::SEMICOLON);
    incr_decr_expr();
    match(TokenType::RPAREN);
}

void Parser::init_expr() {
    if (check(TokenType::VAR)) {
        assignment();
        assignment_tail();
    }
}

void Parser::assignment_tail() {
    if (check(TokenType::COMMA)) {
        match(TokenType::COMMA);
        assignment();
        assignment_tail();
    }
}

void Parser::assignment() {
    match(TokenType::VAR);
    match(TokenType::ASSIGN);
    operand();
}

void Parser::operand() {
    if (check(TokenType::VAR)) {
        match(TokenType::VAR);
    } else if (check(TokenType::NUM)) {
        match(TokenType::NUM);
    } else {
        throw ParserError("Ожидался операнд (VAR или NUM)");
    }
}

void Parser::cond_expr() {
    if (check(TokenType::VAR) || check(TokenType::NUM)) {
        simple_cond();
    }
}

void Parser::simple_cond() {
    operand();
    match(TokenType::COMPAR);
    operand();
}

void Parser::incr_decr_expr() {
    if (check(TokenType::VAR)) {
        match(TokenType::VAR);
        incr_decr_operator();
    }
}

void Parser::incr_decr_operator() {
    if (check(TokenType::INCR)) {
        match(TokenType::INCR);
    } else if (check(TokenType::DECR)) {
        match(TokenType::DECR);
    } else {
        throw ParserError("Ожидался оператор ++ или --");
    }
}

void Parser::print_expr() {
    if (check(TokenType::VAR)) {
        match(TokenType::VAR);
        print_tail();
    } else if (check(TokenType::NUM)) {
        match(TokenType::NUM);
    } else {
        throw ParserError("Ожидался операнд в print");
    }
}

void Parser::print_tail() {
    if (check(TokenType::INCR) || check(TokenType::DECR)) {
        incr_decr_operator();
    }
}