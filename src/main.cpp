#include "scanner.hpp"
#include "parser.hpp"
#include "exceptions.hpp"

#include <memory>
#include <limits>

std::shared_ptr<std::istream> chooseInputStream();

int main() {
    try {
        auto stream = chooseInputStream();
        Scanner scanner(*stream);

        auto tokens = scanner.processTokens();

        // std::cout << "Получены токены: \n";
        // for (auto& token : tokens) {
        //     std::cout << static_cast<int>(token.type) << ": " << token.lexeme << "\n";
        // }
        // std::cout << std::endl;

        Analyzer parser(tokens);
        parser.parse();
        parser.printVariables();

    }
    catch (ScannerError& ex) {
        std::clog << "Ошибка сканера: " << ex.what() << std::endl;
    }    
    catch (ParserError& ex) {
        std::clog << "Синтаксическая ошибка: " << ex.what() << std::endl;
    }
    catch (SemanticError& ex) {
        std::clog << "Семантическая ошибка: " << ex.what() << std::endl;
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