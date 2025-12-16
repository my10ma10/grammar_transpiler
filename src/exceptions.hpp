#pragma once
#include <stdexcept>
#include <exception>
#include <string>

class ScannerError : public std::logic_error {
    std::string message_;
public:
    ScannerError(const char* const message) noexcept;
    ScannerError(const std::string& message) noexcept;
    
    virtual const char * what() const noexcept;
};


class ParserError : public std::logic_error {
    std::string message_;
public:
    ParserError(const char* const message) noexcept;
    ParserError(const std::string& message) noexcept;

    virtual const char * what() const noexcept;
};

class SemanticError : public std::logic_error {
    std::string message_;
public:
    SemanticError(const char* const message) noexcept;
    SemanticError(const std::string& message) noexcept;

    virtual const char * what() const noexcept;
};
