#include "scanner.hpp"
#include <fstream>

std::istream& operator>>(std::istream& is, StreamChoice& ch) {
    int tmp;
    if (is >> tmp) {
        ch = static_cast<StreamChoice>(tmp);
    }
    return is;
}

Scanner::Scanner(std::istream &s) : stream_(s) {}

std::string Scanner::processTokens() {
    char buf_ch;

    while (stream_.get(buf_ch)) {
        if (buf_ch == '\n') {
            break;
        }
        str_.push_back(buf_ch);
    }
    return str_;
}

Token::Token(TokenType t, const std::string& l, int v) 
        : type(t), lexeme(l), value(v) {}
