// Консольный логгер для вывода сообщений в stdout.
#ifndef CONSOLE_HPP
#define CONSOLE_HPP
// Интерфейс логгера.
#include "IO.hpp"
// Для std::cout.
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
            // Прямой вывод в стандартный поток.
            std::cout << str << std::endl;
        }
        // Лог всех строк из вектора.
        auto log_all(const std::vector<Str> &str) -> void 
        {
            // Печатаем каждую строку в отдельной строке.
            for (auto &&obj : str)
            {
                // Каждая строка пишется отдельно.
                std::cout << obj << std::endl;
            }
        }
    };

}
// Конец заголовка консольного логгера.
#endif
