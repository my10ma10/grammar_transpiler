#pragma once

#include <unordered_map>
#include <string>

#include "exceptions.hpp"


struct SymbolTable {
    std::unordered_map<std::string, int> table;

    int* lookup(const std::string& name);

    void insert(const std::string& name, int value);

    bool exists(const std::string& name) const;

};