// Стандартные библиотеки для работы с путями, вводом/выводом, памятью и строками.
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>

// Внутренние заголовки проекта: движок, исключения и компоненты пайплайна.
#include "algebra/engine.hpp"
#include "algebra/exception.hpp"
#include "interface/console.hpp"
#include "interface/file.hpp"
#include "interface/interpretator.hpp"
#include "interface/parser.hpp"
#include "interface/processor.hpp"

// Точка входа приложения: собираем зависимости и запускаем обработку файла.
int main(int argc, char **argv)
{
    // Создаем компоненты конвейера: чтение, парсинг, валидация, исполнение и логирование.
    auto reader = std::make_unique<file::FileReader>();
    auto parser = std::make_unique<prs::BaseParser>();
    auto validator = std::make_unique<intr::Validator>();
    auto executor = std::make_unique<exec::Executor>();
    auto logger = std::make_unique<console::ConsoleLogger>();

    // Передаем владение компонентами движку.
    AlgebraEngine engine(std::move(reader),
                         std::move(parser),
                         std::move(validator),
                         std::move(executor),
                         std::move(logger));

    // Определяем путь к входному файлу: из аргументов или по умолчанию.
    std::string path;
    if (argc > 1)
    {
        // Если путь передан явно, используем его.
        path = argv[1];
    }
    else
    {
        // Иначе строим путь к test.txt относительно исполняемого файла.
        std::filesystem::path exe_path = argv[0];
        if (exe_path.is_absolute())
        {
            // Абсолютный путь: берем родительскую папку и поднимаемся на уровень выше.
            path = (exe_path.parent_path() / ".." / "test.txt").lexically_normal().string();
        }
        else
        {
            // Относительный путь: используем стандартный вариант.
            path = "../test.txt";
        }
    }

    // Запускаем обработку и ловим ошибки домена.
    try
    {
        // Основной вызов движка.
        engine.process(path);
    }
    catch (const exc::Exception &e)
    {
        // Печатаем сообщение об ошибке и возвращаем ненулевой код.
        std::cerr << e.what() << std::endl;
        return 1;
    }
    // Успешное завершение.
    return 0;
}
