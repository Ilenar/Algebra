// Заголовок движка, который связывает этапы пайплайна и выполняет команды.
#ifndef ENGINE_HPP
#define ENGINE_HPP

// Стандартные библиотеки для умных указателей, строк и коллекций.
#include <memory>
#include <string>
#include <vector>

// Интерфейсы пайплайна и таблица синтаксиса.
#include "interface/pipeline.hpp"
#include "interface/syntax.hpp"

namespace db
{
    // Предварительное объявление контейнера параметров из "базы".
    class ParamsContainer;
}

// Placeholder for future execution context dependencies.
class ProcessContext
{
};

// Движок выполняет цикл: чтение -> парсинг -> валидация -> выполнение -> лог.
class AlgebraEngine : public pln::IPipeLine
{
public:
    // Псевдонимы для удобства работы с данными и токенами.
    using Data = std::vector<std::string>;
    using Token = std::string;
    using Tokens = std::vector<std::vector<Token>>;

    // Конструктор принимает все компоненты конвейера.
    AlgebraEngine(std::unique_ptr<IO::IReader> reader,
                  std::unique_ptr<prs::IParser> parser,
                  std::unique_ptr<intr::IValidator> validator,
                  std::unique_ptr<exec::IExecutor> executor,
                  std::unique_ptr<IO::ILogger> logger);
    // Деструктор по умолчанию.
    ~AlgebraEngine();

    // Запускает обработку файла по пути.
    auto process(std::string path) -> void;

private:
    // Преобразует строку в число или берет значение из контейнера параметров.
    static auto parse_value(const std::string &token,
                            db::ParamsContainer &vars) -> double;
    // Заглушки команд только для регистрации сигнатур в синтаксисе.
    static auto cmd_set(std::string, std::string) -> std::string;
    static auto cmd_pow(std::string, std::string, std::string) -> std::string;
    static auto cmd_sum(std::string, std::string, std::string) -> std::string;
    static auto cmd_out(std::string, std::string) -> std::string;
    // Инициализирует таблицу синтаксиса доступных команд.
    auto init_syntax() -> void;

    // Таблица синтаксиса (описание команд и их аргументов).
    stx::BaseSyntaxTable table;
};

// Конец заголовка движка.
#endif // ENGINE_HPP
