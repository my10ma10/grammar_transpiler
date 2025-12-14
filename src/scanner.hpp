#pragma once
#include <iostream>
#include <fstream>
#include <string>

/*
    Сканер(лексический анализатор), превращающий поток лексем 
(символов из входного потока) в поток токенов, он должен 
быть отделен от остальных частей программы. 

    Входной поток должен быть пользовательским, будь то ввод 
в терминале или чтение из переданного файла, но никак не 
захардкоженные примеры.
*/

enum class TokenType {
    I = 0,
    END
    
};


enum class StreamChoice {
    UNEXP = 0, FILE = 1, CIN = 2
};

std::istream& operator>>(std::istream& is, StreamChoice& ch);

struct Token {
    TokenType type;
    std::string lexeme;
    int value;

    Token(TokenType t, const std::string& l, int v = 0);
};


class Scanner {
    std::string str_;
    std::istream& stream_;

public:
    Scanner(std::istream& s = std::cin);

    Scanner(const Scanner& other) = default;
    Scanner& operator=(const Scanner& other) = default;

    std::string processTokens();




private: 


};