#include "scanner.hpp"
#include "parser.hpp"
#include "exceptions.hpp"
#include "interpreter.hpp"

#include <memory>
#include <limits>

std::shared_ptr<std::istream> chooseInputStream();

int main() {
    try {
        auto stream = chooseInputStream();
        Scanner scanner(*stream);

        auto tokens = scanner.processTokens();

        SemanticParser parser(tokens);
        auto p_ast = parser.parse();

        Interpreter interpreter;
        std::cout << "\nВывод программы: \n";
        interpreter.execute(p_ast.get());
        interpreter.printSymbolTable();

    }
    catch (std::runtime_error& ex) {
        std::cerr << "Ошибка выполнения: " << ex.what() << std::endl;
    } 
    catch (ScannerError& ex) {
        std::cerr << "Ошибка сканера: " << ex.what() << std::endl;
    }    
    catch (ParserError& ex) {
        std::cerr << "Синтаксическая ошибка: " << ex.what() << std::endl;
    }
    catch (SemanticError& ex) {
        std::cerr << "Семантическая ошибка: " << ex.what() << std::endl;
    }
    catch (const std::exception& ex) {
        std::cerr << "Неизвестная ошибка: " << ex.what() << std::endl;
    }
    return 0;
}


std::shared_ptr<std::istream> chooseInputStream() {
    std::cout   << "Выберите поток ввода лексем\n" 
                << "1. Файл\n" 
                << "2. Стандартный поток ввода (одна строка)\n";
                

    StreamChoice choice = StreamChoice::UNEXP;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (choice == StreamChoice::FILE) {
        std::string filename;

        std::cout << "Введите имя файла: ";

        std::getline(std::cin, filename);


        auto fileStream = std::make_shared<std::ifstream>(filename);
        
        if (!*fileStream) {
            throw std::runtime_error("Ошибка открытия файла");
        }

        return fileStream;
    }
    else if (choice == StreamChoice::CIN) {
        std::cout << "Введите токены: ";

        return std::shared_ptr<std::istream>(
            &std::cin,
            [](std::istream*) {} 
        ); 
    }

    throw std::invalid_argument("Ошибка выбора потока ввода");
        
}   