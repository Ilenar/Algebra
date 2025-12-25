#include <iostream>
#include <cmath>
#include <filesystem>
#include <memory>
#include <sstream>
#include <unordered_map>
#include "interface/pipeline.hpp"
#include "interface/syntax.hpp"
#include "interface/file.hpp"
#include "interface/console.hpp"
// class ParamContainer : public IParamContainer{}; //зависит от SyntaxTable
// class FuncContainer : public IFuncContainer {}; //зависит от SyntaxTable

// Контекст выполнения (заглушка для зависимости от контейнеров/таблицы синтаксиса).
class ProcessContext
{ // зависит от IParamContainer, IFuncContainer, ISyntaxTable и предоставляет информацию для интерфейсов
};
// Основной движок: реализует конвейер обработки команд.
class AlgebraEngine : public pln::IPipeLine // зависит от IExecutor, IValidator, IParser, IReader, ILogger, внутри себя создает и курирует ProcessContext
{

public:
    // Типы для удобства работы с текстом.
    using Data = std::vector<std::string>;
    using Token = std::string;
    using Tokens = std::vector<std::vector<Token>>;
    // Конструктор: принимает все компоненты конвейера.
    AlgebraEngine(std::unique_ptr<IO::IReader> reader,
                  std::unique_ptr<prs::IParser> parser,
                  std::unique_ptr<intr::IValidator> validator,
                  std::unique_ptr<exec::IExecutor> executor,
                  std::unique_ptr<IO::ILogger> logger)
        : IPipeLine(std::move(reader),
                    std::move(parser),
                    std::move(validator),
                    std::move(executor),
                    std::move(logger))
    {
        // Инициализируем таблицу синтаксиса команд.
        init_syntax();
    }
    // Деструктор по умолчанию.
    ~AlgebraEngine() {}
    // Основной метод обработки файла.
    auto process(std::string path) -> void
    {
        // Читаем исходные строки.
        Data data = this->reader_->read(path);
        // Парсим строки в токены.
        Tokens tokens = this->parser_->parse(data);
        // Валидируем токены по таблице синтаксиса.
        if (!this->validator_->validate(tokens, table))
        {
            // Логируем ошибку, если логгер задан.
            if (this->logger_)
            {
                this->logger_->log("Invalid input data");
            }
            // Прерываем обработку.
            return;
        }

        // Контейнер переменных в виде чисел.
        std::unordered_map<std::string, double> vars;
        // Проходим по каждой строке токенов.
        for (const auto &token : tokens)
        {
            // Пропускаем пустые строки.
            if (token.empty())
            {
                continue;
            }
            // Имя команды хранится в первом токене.
            const std::string &cmd = token[0];
            // Обработка команды SET.
            if (cmd == "SET")
            {
                // Проверяем количество аргументов.
                if (token.size() != 3)
                {
                    throw exc::wrong_arg_count("SET");
                }
                // Сохраняем значение переменной.
                vars[token[1]] = parse_value(token[2], vars);
            }
            // Обработка команды POW.
            else if (cmd == "POW")
            {
                // Проверяем количество аргументов.
                if (token.size() != 4)
                {
                    throw exc::wrong_arg_count("POW");
                }
                // База и степень могут быть числами или переменными.
                const double base = parse_value(token[2], vars);
                const double exponent = parse_value(token[3], vars);
                // Возводим в степень и сохраняем.
                vars[token[1]] = std::pow(base, exponent);
            }
            // Обработка команды SUM.
            else if (cmd == "SUM")
            {
                // Проверяем количество аргументов.
                if (token.size() != 4)
                {
                    throw exc::wrong_arg_count("SUM");
                }
                // Складываем два значения.
                const double lhs = parse_value(token[2], vars);
                const double rhs = parse_value(token[3], vars);
                vars[token[1]] = lhs + rhs;
            }
            // Обработка команды OUT.
            else if (cmd == "OUT")
            {
                // Команда принимает 1 или 2 аргумента.
                if (token.size() < 2 || token.size() > 3)
                {
                    throw exc::wrong_arg_count("OUT");
                }
                // Получаем значение для вывода.
                const double value = parse_value(token[1], vars);
                // Формируем строку вывода.
                std::ostringstream oss;
                oss << value;
                // Пишем либо в логгер, либо в stdout.
                if (this->logger_)
                {
                    this->logger_->log(oss.str());
                }
                else
                {
                    std::cout << oss.str() << std::endl;
                }
            }
            else
            {
                // Неизвестная команда.
                throw exc::unknown_data(cmd);
            }
        }
    }
    private:
    // Разбирает токен: сначала как переменную, затем как число.
    static auto parse_value(const std::string &token,
                            const std::unordered_map<std::string, double> &vars) -> double
    {
        // Пытаемся найти значение в таблице переменных.
        auto it = vars.find(token);
        if (it != vars.end())
        {
            return it->second;
        }
        // Если не нашли, пытаемся преобразовать строку в число.
        try
        {
            size_t idx = 0;
            double value = std::stod(token, &idx);
            // Проверяем, что вся строка была числом.
            if (idx == token.size())
            {
                return value;
            }
        }
        catch (const std::exception &)
        {
            // Игнорируем исключение и падаем ниже с ошибкой неизвестных данных.
        }
        // Если не переменная и не число, это ошибка.
        throw exc::unknown_data(token);
    }
    // Заглушки команд для таблицы синтаксиса (сигнатуры).
    static auto cmd_set(std::string, std::string) -> std::string { return {}; }
    static auto cmd_pow(std::string, std::string, std::string) -> std::string { return {}; }
    static auto cmd_sum(std::string, std::string, std::string) -> std::string { return {}; }
    static auto cmd_out(std::string, std::string) -> std::string { return {}; }
    // Регистрирует известные команды в таблице синтаксиса.
    auto init_syntax() -> void
    {
        // Каждая команда сопоставляется с заглушкой функции.
        table.add_command("SET", &cmd_set);
        table.add_command("POW", &cmd_pow);
        table.add_command("SUM", &cmd_sum);
        table.add_command("OUT", &cmd_out);
    }
    // Таблица синтаксиса команд.
    stx::BaseSyntaxTable table;
};
// Точка входа приложения.
int main(int argc, char **argv)
{
    // Создаем компоненты конвейера.
    auto reader = std::make_unique<file::FileReader>();
    auto parser = std::make_unique<prs::BaseParser>();
    auto validator = std::make_unique<intr::Validator>();
    auto executor = std::make_unique<exec::Executor>();
    auto logger = std::make_unique<console::ConsoleLogger>();
    // Собираем движок.
    AlgebraEngine engine(std::move(reader),
                         std::move(parser),
                         std::move(validator),
                         std::move(executor),
                         std::move(logger));
    // Определяем путь к входному файлу.
    std::string path;
    // Если путь передан аргументом, используем его.
    if (argc > 1)
    {
        path = argv[1];
    }
    else
    {
        // Иначе строим путь относительно исполняемого файла.
        std::filesystem::path exe_path = argv[0];
        if (exe_path.is_absolute())
        {
            // Абсолютный путь: поднимаемся в родительскую директорию.
            path = (exe_path.parent_path() / ".." / "test.txt").lexically_normal().string();
        }
        else
        {
            // Относительный путь: берем ../test.txt.
            path = "../test.txt";
        }
    }
    // Выполняем обработку с обработкой ошибок.
    try
    {
        engine.process(path);
    }
    catch (const exc::Exception &e)
    {
        // Печатаем сообщение об ошибке.
        std::cerr << e.what() << std::endl;
        return 1;
    }
    // Успешное завершение.
    return 0;
}
