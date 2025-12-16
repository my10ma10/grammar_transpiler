#include "parser.hpp"

Analyzer::Analyzer(const std::vector<Token>& tokens) 
    : tokens_(tokens), pos_(0) {}


void Analyzer::parse() {
    for_loop();
    
    if (!check(TokenType::END)) {
        throw ParserError("Ожидался конец ввода, получены лишние токены");
    }
    
    std::clog << "Разбор завершён" << std::endl;
}

void Analyzer::printVariables() const {
        std::cout << "\nТаблица переменных:" << std::endl;
        for (const auto& [name, value] : variables_) {
            std::cout << name << " = " << value << std::endl;
        }
    }

const Token& Analyzer::current() const {
    if (pos_ >= tokens_.size()) {
        throw ParserError("Неожиданный конец ввода");
    }
    return tokens_[pos_];
}

bool Analyzer::check(TokenType type) const {
    return pos_ < tokens_.size() && current().type == type;
}

void Analyzer::match(TokenType type) {
    if (!check(type)) {
        throw ParserError("Ожидался токен типа " + 
            std::to_string(static_cast<int>(type)) + ", получен " + 
            std::to_string(static_cast<int>(current().type)));
    }
    pos_++;
}

int Analyzer::getVariable(const std::string& name) {
    if (variables_.find(name) == variables_.end()) {
        ParserError(std::string("Переменная `") + name + "` не инициализирована");
    }
    return variables_[name];
}

void Analyzer::setVariable(const std::string& name, int value) {
    variables_[name] = value;
}

void Analyzer::for_loop() {
    if (check(TokenType::FOR)) {
        match(TokenType::FOR);

        brace_expr();
        for_loop();
        
        match(TokenType::PRINT);

        match(TokenType::LPAREN);
        print_expr();
        match(TokenType::RPAREN);

        for_loop();
    }
}

void Analyzer::brace_expr() {
    match(TokenType::LPAREN);
    
    init_expr();
    match(TokenType::SEMICOLON);

    cond_expr();

    match(TokenType::SEMICOLON);

    incr_decr_expr();
    
    match(TokenType::RPAREN);

}

void Analyzer::init_expr() {
    if (check(TokenType::VAR)) {
        assignment();
        assignment_tail();
    }
    // eps
}

void Analyzer::assignment_tail() {
    if (check(TokenType::COMMA)) {
        match(TokenType::COMMA);
        assignment();
        assignment_tail();
    }
    // eps
}

void Analyzer::assignment() {
    if (!check(TokenType::VAR)) {
        throw ParserError("Левый операнд должен быть переменной");
    }

    std::string varName = current().lexeme;
    match(TokenType::VAR);
    match(TokenType::ASSIGN);
    int value = operand();
    
    setVariable(varName, value);
}

int Analyzer::operand() {
    if (check(TokenType::VAR)) {
        std::string varName = current().lexeme;

        match(TokenType::VAR);

        return getVariable(varName);
    } 
    else if (check(TokenType::NUM)) {
        int value = current().value.value_or(0);

        match(TokenType::NUM);
        
        return value;
    } 
    else {
        throw ParserError("Ожидался операнд (VAR или NUM)");
    }
}

bool Analyzer::cond_expr() {
    if (check(TokenType::VAR) || check(TokenType::NUM)) {
        return simple_cond();
    }
    return true; // eps
}

bool Analyzer::simple_cond() {
    if (!check(TokenType::VAR)) {
        throw ParserError("Левый операнд условия должен быть переменной");
    }

    int left = operand();
    match(TokenType::COMPAR);
    int right = operand();
    
    return left < right;
}

void Analyzer::incr_decr_expr() {
    if (check(TokenType::VAR)) {
        std::string varName = current().lexeme;
        match(TokenType::VAR);
        
        // Проверяем, что переменная инициализирована
        if (variables_.find(varName) == variables_.end()) {
            throw ParserError("Переменная '" + varName + "' не инициализирована");
        }
        
        incr_decr_operator(varName);
    }
    // eps
}

void Analyzer::incr_decr_operator(const std::string& varName) {
    if (check(TokenType::INCR)) {
        match(TokenType::INCR);
        variables_[varName]++;
    } 
    else if (check(TokenType::DECR)) {
        match(TokenType::DECR);
        variables_[varName]--;
    } 
    else {
        throw ParserError("Ожидался оператор ++ или --");
    }
}

void Analyzer::print_expr() {
    std::string varName = current().lexeme;
    
    if (check(TokenType::VAR)) {
        match(TokenType::VAR);
        
        if (variables_.find(varName) == variables_.end()) {
            throw ParserError("Переменная '" + varName + "' не инициализирована");
        }
        
        int value = variables_[varName];
        
        if (check(TokenType::INCR) || check(TokenType::DECR)) {
            print_tail(varName);
        }
    } 
    else if (check(TokenType::NUM)) {
        int value = current().value.value_or(0);
        match(TokenType::NUM);
    } 
    else {
        throw ParserError("Ожидался операнд в print");
    }
}

void Analyzer::print_tail(const std::string& varName) {
    if (check(TokenType::INCR)) {
        match(TokenType::INCR);
        variables_[varName]++;
    } else if (check(TokenType::DECR)) {
        match(TokenType::DECR);
        variables_[varName]--;
    }
}