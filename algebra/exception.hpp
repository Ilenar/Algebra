// Заголовок с доменными исключениями для проекта.
#ifndef EXCEPTION_HPP
#define EXCEPTION_HPP

#include <string>

// Пространство имен для исключений.
namespace exc
{
    // Базовый тип исключений библиотеки.
    class Exception
    {
    protected:
        // Хранимое сообщение об ошибке.
        std::string message_;

    public:
        // Сохраняет переданное сообщение.
        explicit Exception(const std::string &msg) noexcept : message_(msg) {}
        // Возвращает сообщение как C-строку.
        const char *what() const noexcept { return message_.c_str(); }
    };

    // Ошибка: некорректные входные данные.
    // Ошибка: некорректные входные данные.
    struct invalid_data : public Exception
    {
        // Формирует сообщение с деталями.
        explicit invalid_data(const std::string &msg)
            : Exception("Invalid data: " + msg) {}
    };
    // Ошибка: файл не удалось открыть.
    // Ошибка: файл не удалось открыть.
    struct file_not_open : public Exception
    {
        // Формирует сообщение с именем файла.
        explicit file_not_open(const std::string &msg)
            : Exception("File dosn`t open: " + msg) {}
    };

    // Ошибка: деление на ноль.
    // Ошибка: деление на ноль.
    struct division_by_zero : public Exception
    {
        // Формирует сообщение с контекстом.
        explicit division_by_zero(const std::string &msg)
            : Exception("Division by zero: " + msg) {}
    };

    // Ошибка: несоответствие размеров (например, матриц).
    // Ошибка: несоответствие размеров (например, матриц).
    struct dimension_mismatch : public Exception
    {
        // Формирует сообщение с контекстом.
        explicit dimension_mismatch(const std::string &msg)
            : Exception("Dimension mismatch: " + msg) {}
    };

    // Ошибка: требуемые данные не заданы.
    // Ошибка: требуемые данные не заданы.
    struct unspecified_data : public Exception
    {
        // Формирует сообщение с контекстом.
        explicit unspecified_data(const std::string &msg)
            : Exception("Unspecified data: " + msg) {}
    };

    // Ошибка: неизвестные данные.
    // Ошибка: неизвестные данные.
    struct unknown_data : public Exception
    {
        // Формирует сообщение с контекстом.
        explicit unknown_data(const std::string &msg)
            : Exception("Unknown data: " + msg) {}
    };

    // Ошибка: неопределенные данные.
    // Ошибка: неопределенные данные.
    struct undefined_data : public Exception
    {
        // Формирует сообщение с контекстом.
        explicit undefined_data(const std::string &msg)
            : Exception("Undefined data: " + msg) {}
    };
    // Ошибка: функция не найдена.
    // Ошибка: функция не найдена.
    struct func_not_found : public Exception
    {
        // Формирует сообщение с именем функции.
        explicit func_not_found(const std::string &msg)
            : Exception("Function not found: " + msg) {}
    };
    // Ошибка: неверное число аргументов.
    // Ошибка: неверное число аргументов.
    struct wrong_arg_count : public Exception
    {
        // Формирует сообщение с именем функции (если передано).
        explicit wrong_arg_count(const std::string &msg = " ")
            : Exception("Wrong number of arguments for function: " + msg) {}

    };
    // Ошибка: преобразование типа не удалось.
    // Ошибка: преобразование типа не удалось.
    struct type_convert_error : public Exception
    {
        // Формирует сообщение с контекстом.
        explicit type_convert_error(const std::string &msg = " ")
            : Exception("Type conversion failed " + msg) {}
    };
} // namespace exc

// Конец заголовка исключений.
#endif // EXCEPTION_HPP
