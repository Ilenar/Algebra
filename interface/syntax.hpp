// Таблица синтаксиса команд и их сигнатур.
#ifndef SYNTAX_HPP
#define SYNTAX_HPP

// Стандартные библиотеки для строк, контейнеров и исключений.
#include <fstream>
#include <string>
#include <any>
#include <memory>
#include <vector>
#include <unordered_map>
#include <stdexcept>
// Утилиты для разложения сигнатур функций.
#include "tool.hpp"

namespace stx
{
    // Описание синтаксической строки команды.
    struct CodeLine
    {

        // Код типа одного аргумента.
        using Arg = int;
        // Список кодов типов аргументов.
        using Args = std::vector<Arg>;

        // Имя команды.
        std::string name;
        // Типы аргументов.
        Args args;
        // Тип аргумента-назначения (например, переменная результата).
        Arg target_arg;
    };

    // Интерфейс таблицы синтаксиса.
    class ISyntaxTable
    {
    public:
        // Тип имени команды.
        using Name = std::string;
        // Виртуальный деструктор для интерфейса.
        virtual ~ISyntaxTable() = default;
        template <typename F>
        // Добавляет команду, выводя сигнатуру из функции.
        auto add_command(Name name, F f);
        // Возвращает описание команды по имени.
        virtual auto get_command(const Name &name) -> CodeLine = 0;
        // Заглушка для расширения типов.
        virtual auto add_type() -> void {} // чисто гипететически возможно реализовать
    };
    // Базовая реализация таблицы синтаксиса.
    class BaseSyntaxTable : public ISyntaxTable
    {
    public:
        using Name = ISyntaxTable::Name;
        // Деструктор по умолчанию.
        ~BaseSyntaxTable() override = default;
        template <typename F>
        // Регистрирует команду и сохраняет ее сигнатуру.
        auto add_command(const Name &name, F func) -> void
        {
            using SignatureFunc = F;
            using Info = tool::DecompozeFunc<SignatureFunc>;
            Info info;
            // Формируем описание команды.
            CodeLine line;
            line.name = name;
            // Если сигнатура не пуста, заполняем target и args.
            if (!info.sig_code.empty())
            {
                // Первый элемент — тип целевого аргумента.
                line.target_arg = info.sig_code[0];
                // Остальные типы - входные аргументы.
                for (size_t i = 1; i < info.sig_code.size(); i++)
                {
                    // Добавляем тип очередного аргумента.
                    line.args.push_back(info.sig_code[i]);
                }
            }
            else
            {
                // Для команд без аргументов ставим -1.
                line.target_arg = -1;
            }
            // Сохраняем описание команды.
            commandSyntax[line.name] = line;
            return;
        }
        // Получает описание команды по имени или кидает исключение.
        auto get_command(const Name &name) -> CodeLine override
        {
            // Ищем команду в хранилище.
            auto it = commandSyntax.find(name);
            if (it == commandSyntax.end())
            {
                // Если команды нет, бросаем исключение.
                throw std::runtime_error(name); // исправить
            }
            // Возвращаем копию найденной записи.
            CodeLine f = it->second;
            return f;
        }

    private:
        // Хранилище синтаксиса: имя -> описание команды.
    std::unordered_map<Name, CodeLine> commandSyntax;
    };
} // namespace file

// Конец заголовка синтаксиса.
#endif // LIBRARY_HPP
