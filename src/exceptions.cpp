#include "exceptions.hpp"

ScannerError::ScannerError(const char* const message) noexcept
    : std::logic_error(message), message_(message) {}

ScannerError::ScannerError(const std::string& message) noexcept 
    : std::logic_error(message), message_(message) {}

const char* ScannerError::what() const noexcept {
    return message_.c_str();
}


ParserError::ParserError(const char *const message) noexcept
    : std::logic_error(message), message_(message) {}

ParserError::ParserError(const std::string& message) noexcept 
    : std::logic_error(message), message_(message) {}

const char* ParserError::what() const noexcept {
    return message_.c_str();
}


SemanticError::SemanticError(const char *const message) noexcept
    : std::logic_error(message), message_(message) {}

SemanticError::SemanticError(const std::string& message) noexcept 
    : std::logic_error(message), message_(message) {}

const char* SemanticError::what() const noexcept {
    return message_.c_str();
}

