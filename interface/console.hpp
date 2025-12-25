#ifndef CONSOLE_HPP
#define CONSOLE_HPP
#include "IO.hpp"
#include <iostream>

namespace console
{
    // Логгер, печатающий в std::cout.
    class ConsoleLogger : public IO::ILogger
    {
    public:
        // Тип строки.
        using Str = std::string;
        // Конструктор по умолчанию.
        ConsoleLogger() {}
        // Деструктор по умолчанию.
        ~ConsoleLogger() {}
        // Лог одной строки.
        auto log(const Str &str) -> void override
        {
            std::cout << str << std::endl;
        }
        // Лог всех строк из вектора.
        auto log_all(const std::vector<Str> &str) -> void 
        {
            // Печатаем каждую строку в отдельной строке.
            for (auto &&obj : str)
            {
                std::cout << obj << std::endl;
            }
        }
    };

}
#endif
