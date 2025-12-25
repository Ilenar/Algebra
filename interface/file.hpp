#ifndef FILE_HPP
#define FILE_HPP
#include "IO.hpp"
#include <vector>
#include "../algebra/exception.hpp"
#include <fstream>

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
                return str;
            }
            // Если ничего не прочитано, возвращаем пустую строку.
            return Str();
        }
        // Проверка: открыт ли файл.
        auto is_open() const -> bool
        {
            return f.is_open();
        }
        // Явное закрытие файла.
        auto close() -> void
        {
            if (f.is_open())
            {
                f.close();
            }
        }

    private:
        // Поток чтения файла.
        std::ifstream f;
    };

}
#endif
