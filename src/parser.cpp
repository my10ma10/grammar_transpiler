#include "parser.hpp"

SemanticParser::SemanticParser(const std::vector<Token>& tokens) 
    : tokens_(tokens), pos_(0) {}


std::unique_ptr<Stmt> SemanticParser::parse() {
    auto stmt = forLoop();
    
    if (!check(TokenType::END)) {
        throw ParserError(
            "Ожидался конец ввода, обнаружены лишние токены"
        );
    }
    
    if (!stmt) {
        throw ParserError("Пустая программа");
    }
    
    return stmt;
}

void SemanticParser::printVariables() const {
    std::cout << "\nТаблица переменных:" << std::endl;
        for (const auto& [name, value] : symbols_.table) {
            std::cout << name << " = " << value << std::endl;
        }
    }

const Token& SemanticParser::current() const {
    if (pos_ >= tokens_.size()) {
        throw ParserError("Неожиданный конец ввода");
    }
    return tokens_[pos_];
}

bool SemanticParser::check(TokenType type) const {
    return pos_ < tokens_.size() && current().type == type;
}

void SemanticParser::match(TokenType type) {
    if (!check(type)) {
        throw ParserError("Ожидался токен типа " + 
            g_tokenTypeNames[static_cast<int>(type)] + ", получен " + 
            g_tokenTypeNames[static_cast<int>(current().type)]
        );
    }
    pos_++;
}

std::unique_ptr<Expr> SemanticParser::operand() {
    if (check(TokenType::VAR)) {
        std::string name = current().lexeme;
        match(TokenType::VAR);
        return std::make_unique<VariableExpr>(name);
    } 
    else if (check(TokenType::NUM)) {
        int value = std::stoi(current().lexeme);
        match(TokenType::NUM);
        return std::make_unique<NumberExpr>(value);
    }
    return std::make_unique<EmptyExpr>();
    // throw ParserError("Ожидался операнд (VAR или NUM)");
}

std::unique_ptr<AssignStmt> SemanticParser::assignment() {
    if (!check(TokenType::VAR)) {
        throw ParserError("Слева от '=' должна быть переменная");
    }
    
    std::string varName = current().lexeme;
    match(TokenType::VAR);
    match(TokenType::ASSIGN);
    auto value = operand();
    
    return std::make_unique<AssignStmt>(varName, std::move(value));
}

void SemanticParser::assignmentTail(std::vector<std::unique_ptr<Stmt>>& assignments) {
    while (check(TokenType::COMMA)) {
        match(TokenType::COMMA);
        assignments.push_back(assignment());
    }
}

std::unique_ptr<Stmt> SemanticParser::initExpr() {
    if (!check(TokenType::VAR)) {
        return nullptr; // eps
    }
    
    std::vector<std::unique_ptr<Stmt>> assignments;
    assignments.push_back(assignment());
    assignmentTail(assignments);
    
    if (assignments.size() == 1) {
        return std::move(assignments[0]);
    }
    
    auto block = std::make_unique<BlockStmt>();
    block->stmts = std::move(assignments);

    return block;
}

std::unique_ptr<Expr> SemanticParser::simpleCond() {
    auto left = operand();

    std::string op = current().lexeme;
    match(TokenType::COMPAR);

    auto right = operand();
    
    return std::make_unique<CompareExpr>(
        op, std::move(left), std::move(right)
    );
}

std::unique_ptr<Expr> SemanticParser::condExpr() {
    if (check(TokenType::VAR) || check(TokenType::NUM)) {
        return simpleCond();
    }
    return nullptr; // eps
}

IncDecType SemanticParser::incrDecrOperator() {
    if (check(TokenType::INCR)) {
        match(TokenType::INCR);
        return IncDecType::Inc;
    } 
    else if (check(TokenType::DECR)) {
        match(TokenType::DECR);
        return IncDecType::Dec;
    }
    throw ParserError("Ожидался оператор ++ или --");
}

std::unique_ptr<Stmt> SemanticParser::incrDecrExpr() {
    if (check(TokenType::VAR)) {
        std::string varName = current().lexeme;
        match(TokenType::VAR);
        IncDecType kind = incrDecrOperator();
        
        return std::make_unique<IncDecStmt>(varName, kind);
    }
    return nullptr; // eps
}

std::unique_ptr<Stmt> SemanticParser::printExpr() {
    if (check(TokenType::VAR)) {
        std::string varName = current().lexeme;
        match(TokenType::VAR);
        
        if (check(TokenType::INCR) || check(TokenType::DECR)) {
            IncDecType kind = incrDecrOperator();
            
            auto block = std::make_unique<BlockStmt>();

            block->stmts.push_back(
                std::make_unique<PrintStmt>(
                    std::make_unique<VariableExpr>(varName)
                )
            );

            block->stmts.push_back(
                std::make_unique<IncDecStmt>(varName, kind)
            );

            return block;
        }
        
        return std::make_unique<PrintStmt>(
            std::make_unique<VariableExpr>(varName)
        );
    } 
    else {
        auto expr = operand();
        return std::make_unique<PrintStmt>(std::move(expr));
    }
}

void SemanticParser::braceExpr(
    std::unique_ptr<Stmt>& init,
    std::unique_ptr<Expr>& cond,
    std::unique_ptr<Stmt>& incr
) {
    match(TokenType::LPAREN);
    
    init = initExpr();
    match(TokenType::SEMICOLON);
    
    cond = condExpr();
    match(TokenType::SEMICOLON);
    
    incr = incrDecrExpr();
    match(TokenType::RPAREN);
}

std::unique_ptr<Stmt> SemanticParser::forLoopImpl() {
    if (!check(TokenType::FOR)) {
        return nullptr; // eps
    }
    
    match(TokenType::FOR);
    
    std::unique_ptr<Stmt> init;
    std::unique_ptr<Expr> cond;
    std::unique_ptr<Stmt> incr;
    
    braceExpr(init, cond, incr);
    
    auto body = std::make_unique<BlockStmt>();
    
    auto nestedLoop = forLoopImpl();
    if (nestedLoop) {
        body->stmts.push_back(std::move(nestedLoop));
    }
    
    if (check(TokenType::PRINT)) {
        match(TokenType::PRINT);
        match(TokenType::LPAREN);
        body->stmts.push_back(printExpr());
        match(TokenType::RPAREN);
    }

    if (check(TokenType::PRINT)) {
        throw SemanticError("Возможен только один 'print'");
    }
    
    return std::make_unique<ForStmt>(
        std::move(init),
        std::move(cond),
        std::move(incr),
        std::move(body)
    );
}

std::unique_ptr<Stmt> SemanticParser::forLoop() {
    return forLoopImpl();
}
