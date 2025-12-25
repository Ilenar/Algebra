#ifndef PROCESSOR_HPP
#define PROCESSOR_HPP
#include <string>
namespace exec
{
    // Интерфейс исполнителя команд.
    class IExecutor
    {
        public:
        // Виртуальный деструктор.
        virtual ~IExecutor() {}
        // Выполняет обработку и возвращает строковый результат.
        virtual auto execute() -> std::string = 0;
    };
    // Простейшая заглушка исполнителя.
    class Executor : public IExecutor
    {
        public:
        // Деструктор по умолчанию.
        ~Executor() {}
        // Возвращает пустую строку (заглушка).
        auto execute() -> std::string override{
            return " ";
        }
    };

}
#endif // LIBRARY_HPP
