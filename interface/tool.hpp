// Утилитарные функции для разбора строк и сигнатур функций.
#ifndef TOOL_HPP
#define TOOL_HPP

// Стандартные библиотеки для строк, контейнеров и работы с типами.
#include <string>
#include <vector>
#include <type_traits>
#include <tuple>

namespace tool
{
    // Кодовая сигнатура типов (int-значения).
    using SignatureCode = std::vector<int>;
    template <typename T>
    // Кодирует одиночный тип в int.
    constexpr static int encodeSingleType();
    template <typename... Types>
    // Кодирует набор типов в вектор сигнатуры.
    static void encodeType(std::vector<int> &sig);
    template <typename _T>
    // Шаблон для распаковки сигнатуры функции (общий случай).
    struct DecompozeFunc
    {
    };
    template <typename R, typename... Args>
    // Специализация для обычных указателей на функции.
    struct DecompozeFunc<R (*)(Args...)>
    {
        // Кортеж типов аргументов.
        using args_tuple = std::tuple<Args...>;
        // Тип возвращаемого значения.
        using return_type = R;
        // Количество аргументов.
        static constexpr size_t arg_count = sizeof...(Args);
        // Кодовая сигнатура аргументов.
        SignatureCode sig_code;
        DecompozeFunc()
        {
            // Если аргументов нет, сигнатура пустая.
            if (arg_count == 0)
                sig_code = {};
            else
                // Иначе кодируем все аргументы.
                encodeType<Args...>(sig_code);
        }
    };
    template <typename... Types>
    // Формирует вектор сигнатуры по списку типов.
    static void encodeType(std::vector<int> &sig)
    {
        constexpr size_t count = sizeof...(Types);
        // Подгоняем размер массива под число типов.
        if (sig.size() != count)
        {
            sig.resize(count);
        }

        int i = 0;
        // Свертка для заполнения сигнатуры.
        ((sig[i++] = encodeSingleType<Types>()), ...); // выражение свертки
    }

    template <typename T>
    // Возвращает код типа (float/string/неизвестно).
    constexpr static int encodeSingleType()
    {
        if constexpr (std::is_same_v<T, float>)
            return 0;
        else if constexpr (std::is_same_v<T, std::string>)
            return 1;
        else
            return -1; // Неподдерживаемый тип
    }
    // Проверяет, что строка ограничена указанными символами.
    inline bool isBounded(std::string line, char bound);

    // Делит строку по разделителю, учитывая кавычки.
    inline std::vector<std::string> split(std::string line, char separator) // используй syntax
    {
        // Результирующий список токенов.
        std::vector<std::string> list;
        // Текущий накапливаемый токен.
        std::string stroka;
        // Флаг: находимся ли внутри кавычек.
        bool in_quotes = false;

        for (size_t i = 0; i < line.size(); i++)
        {
            if (line[i] == '\"')
            {
                // Переключаем режим кавычек и сохраняем сам символ.
                in_quotes = !in_quotes;
                stroka.push_back(line[i]);
            }
            else if (line[i] == separator && !in_quotes)
            {
                // Разделитель снаружи кавычек завершает токен.
                if (!stroka.empty())
                {
                    // Убираем пробелы только если не в кавычках
                    if (!isBounded(stroka, '\"'))
                    {
                        // Убираем пробелы в начале и конце
                        stroka.erase(0, stroka.find_first_not_of(" \t"));
                        stroka.erase(stroka.find_last_not_of(" \t") + 1);
                    }
                    // Сохраняем токен и сбрасываем буфер.
                    list.push_back(stroka);
                    stroka.clear();
                }
            }
            else
            {
                // Накопление символов в текущем токене.
                stroka.push_back(line[i]);
            }
        }

        if (!stroka.empty())
        {
            // Добавляем последний токен после завершения цикла.
            // Убираем пробелы только если не в кавычках
            if (!isBounded(stroka, '\"'))
            {
                stroka.erase(0, stroka.find_first_not_of(" \t"));
                stroka.erase(stroka.find_last_not_of(" \t") + 1);
            }
            list.push_back(stroka);
        }

        // Возвращаем список токенов.
        return list;
    }

    // Проверяет наличие ограничителей в начале и конце строки.
    inline bool isBounded(std::string line, char bound)
    {
        // Возвращаем true, если строка начинается и заканчивается на bound.
        return !line.empty() && line[0] == bound && line[line.size() - 1] == bound;
    }
} // namespace stx

// Конец заголовка утилит.
#endif // SYNTAX_HPP
