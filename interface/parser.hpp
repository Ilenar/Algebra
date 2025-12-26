// Парсер строк исходного кода в набор токенов.
#ifndef PARSER_HPP
#define PARSER_HPP

// Стандартные библиотеки для строк и контейнеров.
#include <iostream>
#include <vector>
#include <string>
// Утилиты разбиения строк.
#include "tool.hpp"

namespace prs
{

    // Структура, описывающая разобранную строку кода.
    struct CodeLine
    {
        // Тип списка аргументов.
        using Args = std::vector<std::string>;
        // Тип одного аргумента.
        using Arg = std::string;
        // Имя команды.
        std::string name;
        // Флаг пустой строки/команды.
        bool empty;
        // Список аргументов.
        Args args;
        // Аргумент назначения (например, переменная результата).
        Arg target_arg;
    };
    // Интерфейс парсера.
    class IParser
    {
    public:
        virtual ~IParser() {}
        // Исходные строки.
        using RawCode = std::vector<std::string>;
        // Один токен.
        using Token = std::string;
        // Токены по строкам.
        using Tokens = std::vector<std::vector<Token>>;

        // Разбор исходных строк в токены.
        virtual auto parse(RawCode data) -> Tokens = 0;
    };
    // Базовый парсер: разбиение по пробелам и чистка CR.
    class BaseParser : public IParser
    {
    public:
        using RawCode = IParser::RawCode;
        using Token = IParser::Token;
        using Tokens = IParser::Tokens;
        // Конструктор по умолчанию.
        BaseParser() {}
        // Деструктор по умолчанию.
        ~BaseParser() {}
        // Основной разбор: split + чистка CR.
        auto parse(RawCode data) -> Tokens override
        {

            // Заранее создаем таблицу токенов.
            Tokens tokens(data.size());
            size_t i = 0;
            // Идем по каждой исходной строке.
            for (auto &&line : data)
            {
                // Делим строку по пробелам.
                std::vector<std::string> splitLine = tool::split(line, ' ');
                // Готовим место под токены строки.
                tokens[i].resize(splitLine.size());
                // Переносим и чистим каждый токен.
                for (size_t j = 0; j < splitLine.size(); j++)
                {
                    // Берем очередной токен строки.
                    std::string token = splitLine[j];
                    // Удаляем CR, если он есть в конце.
                    if (!token.empty() && token.back() == '\r')
                    {
                        // Удаляем символ переноса каретки.
                        token.pop_back();
                    }
                    // Сохраняем очищенный токен.
                    tokens[i][j] = token;
                }
                // Переходим к следующей строке.
                ++i;
            }
            // Возвращаем итоговую таблицу токенов.
            return tokens;
        }
    };

}

// Конец заголовка парсера.
#endif // PARSER_HPP
