// Дополнительные утилиты (архив, не подключен к сборке).
#ifndef TOOL_EXTRAS_HPP
#define TOOL_EXTRAS_HPP

// Стандартные библиотеки для строк, контейнеров и преобразований.
#include <algorithm>
#include <cctype>
#include <string>
#include <type_traits>
#include <vector>

namespace tool
{
    // Приводит строку к верхнему регистру.
    std::string toUppercase(std::string line)
    {
        // Трансформируем каждый символ в верхний регистр.
        std::transform(line.begin(), line.end(), line.begin(), ::toupper);
        return line;
    }

    template <typename T>
    // Унифицированное преобразование строки в число.
    T STOI(const std::string &line)
    {
        if constexpr (std::is_same_v<T, int>)
        {
            // Конвертация в int.
            return std::stoi(line);
        }
        else if constexpr (std::is_same_v<T, double>)
        {
            // Конвертация в double.
            return std::stod(line);
        }
        else
        {
            // Запрещаем неподдерживаемые типы на этапе компиляции.
            static_assert(std::is_same_v<T, int> || std::is_same_v<T, double>,
                          "Unsupported type for STOI");
        }
    }

    // Возвращает срез массива строк [X, Y] включительно.
    std::vector<std::string> slicing(std::vector<std::string> &arr, int X, int Y)
    {
        // Итераторы начала и конца диапазона.
        auto start = arr.begin() + X;
        auto end = arr.begin() + Y + 1;
        // Готовим вектор нужного размера.
        std::vector<std::string> result(Y - X + 1);
        // Копируем диапазон в новый вектор.
        std::copy(start, end, result.begin());
        return result;
    }
} // namespace tool

// Конец заголовка дополнительных утилит.
#endif // TOOL_EXTRAS_HPP
