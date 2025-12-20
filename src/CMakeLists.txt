
add_library(scanner
    scanner.cpp
    scanner.hpp
)

add_library(parser
    parser.cpp
    parser.hpp
)

add_library(ast
    ast.hpp
    ast.cpp
)

add_library(interpreter
    interpreter.hpp
    interpreter.cpp
)

add_library(custom_exceptions
    exceptions.cpp
    exceptions.hpp
)

add_library(symbol_table
    symbol_table.cpp
    symbol_table.hpp
)

add_executable(transpiler main.cpp)

target_link_libraries(transpiler PRIVATE
    parser
    ast
    symbol_table
    custom_exceptions
    interpreter
    scanner
)