#pragma once
#include <iostream>
#include <cctype>
#include <optional>
#include <fstream>
#include <string>
#include <vector>
#include <array>

/*
    Сканер(лексический анализатор), превращающий поток лексем 
(символов из входного потока) в поток токенов, он должен 
быть отделен от остальных частей программы. 

    Входной поток должен быть пользовательским, будь то ввод 
в терминале или чтение из переданного файла, но никак не 
захардкоженные примеры.
*/

enum class TokenType {
    VAR = 0,    // var_name 0
    NUM,        // 10       1
    LPAREN,     // (        2
    RPAREN,     // )        3
    SEMICOLON,  // ;        4
    ASSIGN,     // =        5
    INCR,       // ++       6
    DECR,       // --       7
    COMPAR,     // <        8
    FOR,        // for      9
    PRINT,      // PRINT    10
    COMMA,      // ,        11
    END         // $        12
};

enum class StreamChoice {
    UNEXP = 0, FILE = 1, CIN = 2
};

std::istream& operator>>(std::istream& is, StreamChoice& ch);

struct Token {
    TokenType type;
    std::string lexeme;
    std::optional<int> value;

    Token(TokenType t, const std::string& l, int v = 0);
};

inline std::array<std::string, 13> g_tokenTypeNames = {
    "VAR",       // 0
    "NUM",       // 1  
    "(",    // 2
    ")",    // 3
    ";", // 4
    "=",    // 5
    "++",      // 6
    "--",      // 7
    "<",    // 8
    "for",       // 9
    "print",     // 10
    ",",     // 11
    "END"        // 12
};

class Scanner {
    std::istream& stream_;

public:
    Scanner(std::istream& s = std::cin);

    Scanner(const Scanner& other) = default;
    Scanner& operator=(const Scanner& other) = default;

    std::vector<Token> processTokens();

    bool advance(char& ch);
    int getStreamPeek();


private: 
    bool processIncrDecrOperator(
        std::vector<Token>& tokens, char& ch, char symbol
    );

};