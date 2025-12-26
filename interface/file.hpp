// Реализация чтения данных из файла.
#ifndef FILE_HPP
#define FILE_HPP
// Интерфейс чтения.
#include "IO.hpp"
// Для контейнеров и файловых потоков.
#include <vector>
#include "../algebra/exception.hpp"
#include <fstream>

// Пространство имен для файловых реализаций.
namespace file
{
    // Читает данные из файла.
    class FileReader : public IO::IReader
    {
    public:
        // Типы из интерфейса.
        using Data = IReader::Data;
        using Str = IReader::Str;

        // Конструктор по умолчанию.
        FileReader() {}
        // Деструктор: закрывает файл, если он открыт.
        ~FileReader()
        {
            // Если файл еще открыт, закрываем его.
            if (f.is_open())
            {
                f.close();
            }
        }

        // Читает файл построчно и возвращает данные.
        auto read(Str path) -> Data override
        {
            // Открываем файл по указанному пути.
            f.open(path);
            if (!f.is_open())
            {
                throw exc::file_not_open(path);
            }

            // Читаем содержимое файла построчно.
            // Итоговый массив строк.
            Data data;
            // Читаем до конца файла.
            while (!f.eof())
            {
                // Берем следующую строку.
                auto line = this->get_line();
                // Сохраняем прочитанную строку в массив.
                data.push_back(line);
            }
            // Закрываем файл после чтения.
            f.close();
            return data;
        }
        // Возвращает следующую строку или пустую при EOF.
        auto get_line() -> Str override
        {
            Str str;
            // std::getline возвращает true, если строка прочитана.
            if (std::getline(f, str))
            {
                // Возвращаем успешно прочитанную строку.
                return str;
            }
            // Если ничего не прочитано, возвращаем пустую строку.
            return Str();
        }
        // Проверка: открыт ли файл.
        auto is_open() const -> bool
        {
            // Возвращаем состояние потока.
            return f.is_open();
        }
        // Явное закрытие файла.
        auto close() -> void
        {
            if (f.is_open())
            {
                // Закрываем поток, если он открыт.
                f.close();
            }
        }

    private:
        // Поток чтения файла.
        std::ifstream f;
    };

}
// Конец заголовка FileReader.
#endif
