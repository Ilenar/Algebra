// Интерфейсы и базовая реализация валидатора токенов.
#ifndef INTERPRETATOR_HPP
#define INTERPRETATOR_HPP
// Для std::string.
#include <string>
// Таблица синтаксиса команд.
#include "syntax.hpp"

namespace intr
{
    // Интерфейс валидатора токенов.
    class IValidator
    {
    public:
    // Тип одного токена.
    using Token = std::string;
    // Тип таблицы токенов.
    using Tokens = std::vector<std::vector<Token>>;
    
        virtual ~IValidator() {}
        // Проверяет токены по таблице синтаксиса.
        virtual auto validate(Tokens tokens, stx::ISyntaxTable& table) -> bool = 0;
    };
    // Базовая реализация валидатора.
    class Validator : public IValidator
    {
    private:
    public:
    using Tokens = IValidator::Tokens;
        // Конструктор по умолчанию.
        Validator() {}
        // Реализация проверки.
        auto validate(Tokens tokens, stx::ISyntaxTable& table) -> bool override
        {
            // Проходим по каждой строке токенов.
            for (auto &&token : tokens)
            {
                // Пропускаем пустые строки.
                if (token.empty())
                {
                    continue;
                }
                // Минимум: команда + один аргумент.
                if (token.size() < 2)
                {
                    return false;
                }
                // Получаем описание команды по имени.
                stx::CodeLine command = table.get_command(token[0]);
                // Число аргументов без имени команды и целевого аргумента.
                const size_t arg_count = token.size() - 2;
                // Проверяем соответствие ожидаемой сигнатуре.
                if (command.args.size() != arg_count &&
                    command.args.size() != token.size() - 1)
                {
                    return false;
                }
            }
            
            // Все строки валидны.
            return true;
        }
    };
}
// Конец заголовка валидатора.
#endif // LIBRARY_HPP
