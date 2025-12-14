#include "scanner.hpp"
#include <memory>
#include <limits>

std::shared_ptr<std::istream> chooseInputStream();

int main() {
    try {
        auto stream = chooseInputStream();
        Scanner scanner(*stream);

        auto tokens = scanner.processTokens();
        std::cout << "Полученные токены: " << tokens << std::endl;

    }
    catch (std::exception& ex) {
        std::clog << ex.what() << std::endl;
    }
    return 0;
}

std::shared_ptr<std::istream> chooseInputStream() {
    std::cout   << "Выберите поток ввода лексем\n" 
                << "1. Файл\n" 
                << "2. Стандартный поток ввода (одна строка)\n";
    
                
    Scanner scanner;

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