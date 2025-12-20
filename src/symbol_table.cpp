#include "symbol_table.hpp"

int* SymbolTable::lookup(const std::string& name) {
    auto it = table.find(name);
    if (exists(name)) {
        throw ParserError("Переменная '" + name + "' не инициализирована");
    }
    return &(it->second);
}

void SymbolTable::insert(const std::string& name, int value) {
    table[name] = value;
}

bool SymbolTable::exists(const std::string& name) const {
    auto it = table.find(name);
    return it != table.end();
}