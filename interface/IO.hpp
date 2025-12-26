// Базовые интерфейсы ввода/вывода для пайплайна.
#ifndef IO_HPP
#define IO_HPP

// Стандартные зависимости для строк и контейнеров.
#include <fstream>
#include <string>
#include <vector>
#include "../algebra/exception.hpp"

// Пространство имен для интерфейсов ввода/вывода.
namespace IO
{
    // Интерфейс чтения данных из источника.
    class IReader
    {
    public:
        // Набор строк данных.
        using Data = std::vector<std::string>;
        // Тип строки.
        using Str = std::string;
        // Виртуальный деструктор.
        virtual ~IReader() {}
        // Читает данные из источника по пути/идентификатору.
        virtual auto read(Str path) -> Data = 0;
        // Возвращает следующую строку из источника.
        virtual auto get_line() -> Str = 0;
    };
    // Интерфейс логгера.
    class ILogger
    {
    public:
        // Тип строки.
        using Str = std::string;
        // Виртуальный деструктор.
        virtual ~ILogger() {}
        // Запись одной строки в лог.
        virtual auto log(const Str &str) -> void = 0;
    };
    
}

// Конец заголовка IO.
#endif // LIBRARY_HPP
