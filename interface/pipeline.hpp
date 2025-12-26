// Базовый интерфейс конвейера: определяет общие зависимости.
#ifndef PIPELINE_HPP
#define PIPELINE_HPP
// Для std::unique_ptr.
#include <memory>
// Компоненты конвейера.
#include "IO.hpp"
#include "parser.hpp"
#include "processor.hpp"
#include "interpretator.hpp"

// Пространство имен конвейера.
namespace pln
{
    // Базовый конвейер обработки: reader -> parser -> validator -> executor -> logger.
    class IPipeLine
    {
    public:
        // Конструктор принимает все зависимости конвейера.
        IPipeLine(
            std::unique_ptr<IO::IReader> reader,
            std::unique_ptr<prs::IParser> parser,
            std::unique_ptr<intr::IValidator> validator,
            std::unique_ptr<exec::IExecutor> executor,
            std::unique_ptr<IO::ILogger> logger) : reader_(std::move(reader)),
                                                   parser_(std::move(parser)),
                                                   validator_(std::move(validator)),
                                                   executor_(std::move(executor)),
                                                   logger_(std::move(logger)) {}
            // Виртуальный деструктор для интерфейса.
            virtual ~IPipeLine() {}

        protected:
            // Источник данных.
            std::unique_ptr<IO::IReader> reader_;
            // Парсер входных строк.
            std::unique_ptr<prs::IParser> parser_;
            // Валидатор токенов.
            std::unique_ptr<intr::IValidator> validator_;
            // Исполнитель команд.
            std::unique_ptr<exec::IExecutor> executor_;
            // Логгер результата.
            std::unique_ptr<IO::ILogger> logger_;
        };
    }
// Конец заголовка пайплайна.
#endif // LIBRARY_HPP
