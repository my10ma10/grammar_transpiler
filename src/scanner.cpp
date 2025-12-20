#include "scanner.hpp"
#include "exceptions.hpp"
#include <fstream>

std::istream& operator>>(std::istream& is, StreamChoice& ch) {
    int tmp;
    if (is >> tmp && tmp == 1 || tmp == 2) {
        ch = static_cast<StreamChoice>(tmp);
    }
    return is;
}

Scanner::Scanner(std::istream &s) : stream_(s) {}

std::vector<Token> Scanner::processTokens() {
    std::vector<Token> tokens;
    char ch;

    while (advance(ch)) {
        if (ch == '\n') {
            tokens.emplace_back(Token(TokenType::END, ""));
            break;
        }

        while (std::isspace(ch)) {
            if (!advance(ch)) return tokens;
        }

        if (std::isalpha(ch)) {
            std::string ident;
            
            do {
                ident.push_back(ch);
            }
            while (getStreamPeek() != EOF &&
                    std::isalnum(getStreamPeek()) &&
                    advance(ch));
            
            if (ident == "for") {
                tokens.emplace_back(Token(TokenType::FOR, "for"));
                continue;
            }
            else if (ident == "print") {
                tokens.emplace_back(Token(TokenType::PRINT, "print"));
                continue;
            }
            else if (!std::isdigit(ident[0])) {
                tokens.emplace_back(Token(TokenType::VAR, ident));    
                continue;                
            }
            else {
                throw ScannerError("Не распознан тип токена");
            }
        }

        if (std::isdigit(ch) || (ch == '-' && std::isdigit(getStreamPeek()))) {
            std::string num;

            if (ch == '-') {
                num.push_back(ch);
                advance(ch); 
            }

            do {
                num.push_back(ch);
            }
            while (getStreamPeek() != EOF &&
                    std::isalnum(getStreamPeek()) &&
                    advance(ch));
            
            tokens.emplace_back(Token(TokenType::NUM, num));
            continue;
        }


        if (ch == '(') {
            tokens.emplace_back(Token(TokenType::LPAREN, "("));
            continue;
        }
        if (ch == ')') {
            tokens.emplace_back(Token(TokenType::RPAREN, ")"));
            continue;
        }

        if (ch == '+') {
            if (processIncrDecrOperator(tokens, ch, '+'))
                continue;
        }
        if (ch == '-') {
            if (processIncrDecrOperator(tokens, ch, '-'))
                continue;
        }

        if (ch == '<') {
            tokens.emplace_back(Token(TokenType::COMPAR, "<"));
            continue;
        }
        if (ch == ';') {
            tokens.emplace_back(Token(TokenType::SEMICOLON, ";"));
            continue;
        }
        if (ch == ',') {
            tokens.emplace_back(Token(TokenType::COMMA, ","));
            continue;
        }
        if (ch == '=') {
            tokens.emplace_back(Token(TokenType::ASSIGN, "="));
            continue;
        }
        throw ScannerError(std::string("Неизвестный токен `") + ch + '`');
    }
    if (tokens.back().type != TokenType::END)
        tokens.emplace_back(Token(TokenType::END, ""));

    return tokens;
}

bool Scanner::advance(char& ch) {
    return static_cast<bool>(stream_.get(ch));
}

int Scanner::getStreamPeek() {
    return stream_.peek();
}

bool Scanner::processIncrDecrOperator(
    std::vector<Token>& tokens, char& ch, char symbol
) {
    char next;

    if (!advance(next)) { 
        throw ScannerError(std::string("Неизвестный оператор ") + symbol);
    }

    if (next != symbol) {
        ch = next;
        throw ScannerError(std::string("Неизвестный оператор ") + symbol + next);
    }

    if (getStreamPeek() == symbol) { // +++ or ---
        throw ScannerError("Неизвестный оператор " + std::string(3, symbol));
    }

    if (symbol == '+') {
        tokens.emplace_back(Token(TokenType::INCR, "++"));
    }
    else {
        tokens.emplace_back(Token(TokenType::DECR, "--"));
    }
    return true;
}

Token::Token(TokenType t, const std::string& l, int v) 
        : type(t), lexeme(l), value(std::make_optional<int>(v)) {}
