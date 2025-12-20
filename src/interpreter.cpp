#include "interpreter.hpp"


void Interpreter::execute(Stmt* program) {
    if (!program) {
        throw std::runtime_error("Нет программы для выполнения");
    }
    
    program->execute(symbolTable_);
    std::cout << "\n=== Программа завершена ===" << std::endl;
}

void Interpreter::printSymbolTable() const {
    if (symbolTable_.table.empty()) {
        std::cout << "Таблица переменных пуста" << std::endl;
        return;
    }
    
    std::cout << "\n=== Таблица символов ===" << std::endl;
    for (const auto& [name, value] : symbolTable_.table) {
        std::cout << name << " = " << value << std::endl;
    }
}

std::optional<int> Interpreter::getVariable(const std::string& name) const {
    auto it = symbolTable_.table.find(name);
    
    if (it == symbolTable_.table.end()) {
        return std::nullopt;
    }
    return it->second;
}