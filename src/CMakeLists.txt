
add_library(scanner
    scanner.cpp
    scanner.hpp
)

add_library(parser
    parser.cpp
    parser.hpp
)

add_library(ast
    ast.cpp
    ast.hpp
)

add_library(custom_exceptions
    exceptions.cpp
    exceptions.hpp
)

add_executable(transpiler main.cpp)

target_link_libraries(transpiler PRIVATE
    scanner
    parser
    custom_exceptions
)