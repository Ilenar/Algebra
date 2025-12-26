// Реализация движка обработки.
#include "algebra/engine.hpp"

// Стандартные библиотеки: математика, исключения, ввод/вывод, строки и утилиты.
#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <sstream>
#include <utility>
#include <variant>

// Внутренние зависимости: исключения, учебная алгебра и "база функций/параметров".
#include "algebra/exception.hpp"
#include "algebra/algebra.hpp"
#include "database/funcDB.hpp"
#include "database/paramsDB.hpp"

namespace
{
    // Простейшие операции, которые регистрируем в базе функций.
    auto op_set(float value) -> float { return value; }
    // Сумма через учебную реализацию из algebra.hpp.
    auto op_sum(float lhs, float rhs) -> float { return alg::sum(lhs, rhs); }
    auto op_pow(float base, float exponent) -> float
    {
        // Если степень целая и неотрицательная, используем учебную реализацию.
        double int_part = 0.0;
        const double exp_value = static_cast<double>(exponent);
        if (std::modf(exp_value, &int_part) == 0.0 && int_part >= 0.0)
        {
            const double max_size = static_cast<double>(std::numeric_limits<std::size_t>::max());
            if (int_part <= max_size)
            {
                // Целая степень: применяем alg::pow.
                return alg::pow(base, static_cast<std::size_t>(int_part));
            }
        }
        // Иначе используем std::pow для дробных степеней.
        return static_cast<float>(std::pow(base, exponent));
    }

    // Утилита: извлекает float из Param или бросает исключение.
    auto param_to_float(const db::Param &param) -> float
    {
        // Проверяем тип параметра (0 соответствует float).
        if (param.What() == 0)
        {
            // Возвращаем значение без копии через get_ref().
            return std::get<float>(param.get_ref());
        }
        // Если тип не поддержан, считаем это ошибкой конвертации.
        throw exc::type_convert_error();
    }
}

// Конструктор: передает зависимости базовому пайплайну и инициализирует синтаксис.
AlgebraEngine::AlgebraEngine(std::unique_ptr<IO::IReader> reader,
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
    // Заполняем таблицу синтаксиса доступными командами.
    init_syntax();
}

// Деструктор по умолчанию.
AlgebraEngine::~AlgebraEngine() = default;

// Основной метод: читает файл, парсит, валидирует и выполняет команды.
auto AlgebraEngine::process(std::string path) -> void
{
    // Читаем строки из источника.
    Data data = this->reader_->read(path);
    // Преобразуем строки в токены.
    Tokens tokens = this->parser_->parse(data);
    // Валидируем структуру токенов по таблице синтаксиса.
    if (!this->validator_->validate(tokens, table))
    {
        // При ошибке валидации логируем и выходим без исключения.
        if (this->logger_)
        {
            this->logger_->log("Invalid input data");
        }
        return;
    }

    // Контейнер переменных и база функций для вычислений.
    db::ParamsContainer vars;
    db::ParamsManager manager;
    db::FuncContainer funcs;
    // Регистрируем функции с их сигнатурами.
    funcs.set("SET", &op_set, {type::Type::Float}, manager);
    funcs.set("POW", &op_pow, {type::Type::Float, type::Type::Float}, manager);
    funcs.set("SUM", &op_sum, {type::Type::Float, type::Type::Float}, manager);
    // Проходим по каждой строке токенов и выполняем команду.
    for (const auto &token : tokens)
    {
        // Пропускаем пустые строки.
        if (token.empty())
        {
            continue;
        }
        // Первый токен — имя команды.
        const std::string &cmd = token[0];
        if (cmd == "SET")
        {
            // Проверяем количество аргументов.
            if (token.size() != 3)
            {
                throw exc::wrong_arg_count("SET");
            }
            // Готовим аргументы для базы функций.
            std::vector<db::Param> args;
            args.emplace_back(static_cast<float>(parse_value(token[2], vars)));
            // Вызываем функцию из контейнера и сохраняем результат.
            const auto result = funcs.get(cmd, {type::Type::Float}).execute(std::move(args));
            vars.set(token[1], param_to_float(result));
        }
        else if (cmd == "POW")
        {
            // Проверяем количество аргументов.
            if (token.size() != 4)
            {
                throw exc::wrong_arg_count("POW");
            }
            // Готовим аргументы степени.
            std::vector<db::Param> args;
            args.emplace_back(static_cast<float>(parse_value(token[2], vars)));
            args.emplace_back(static_cast<float>(parse_value(token[3], vars)));
            // Вызываем pow через базу функций и сохраняем результат.
            const auto result = funcs.get(cmd, {type::Type::Float, type::Type::Float})
                                    .execute(std::move(args));
            vars.set(token[1], param_to_float(result));
        }
        else if (cmd == "SUM")
        {
            // Проверяем количество аргументов.
            if (token.size() != 4)
            {
                throw exc::wrong_arg_count("SUM");
            }
            // Готовим аргументы суммы.
            std::vector<db::Param> args;
            args.emplace_back(static_cast<float>(parse_value(token[2], vars)));
            args.emplace_back(static_cast<float>(parse_value(token[3], vars)));
            // Вызываем sum через базу функций и сохраняем результат.
            const auto result = funcs.get(cmd, {type::Type::Float, type::Type::Float})
                                    .execute(std::move(args));
            vars.set(token[1], param_to_float(result));
        }
        else if (cmd == "OUT")
        {
            // OUT допускает 1 или 2 аргумента (лишние отбрасываются).
            if (token.size() < 2 || token.size() > 3)
            {
                throw exc::wrong_arg_count("OUT");
            }
            // Берем значение аргумента (число или переменная).
            const double value = parse_value(token[1], vars);
            // Готовим строку для вывода.
            std::ostringstream oss;
            oss << value;
            // Логируем через логгер, если он есть.
            if (this->logger_)
            {
                this->logger_->log(oss.str());
            }
            else
            {
                // Фолбэк: выводим в стандартный поток.
                std::cout << oss.str() << std::endl;
            }
        }
        else
        {
            // Неизвестная команда — это ошибка входных данных.
            throw exc::unknown_data(cmd);
        }
    }
}

// Преобразует токен в число или извлекает из контейнера переменных.
auto AlgebraEngine::parse_value(const std::string &token,
                                db::ParamsContainer &vars) -> double
{
    // Если токен — имя переменной, возвращаем ее значение.
    if (vars.contains(token))
    {
        const auto &param = vars.get(token);
        if (param.What() == 0)
        {
            return static_cast<double>(std::get<float>(param.get_ref()));
        }
        // Если тип переменной не float, кидаем ошибку конвертации.
        throw exc::type_convert_error();
    }
    // Иначе пытаемся преобразовать токен в число.
    try
    {
        size_t idx = 0;
        double value = std::stod(token, &idx);
        if (idx == token.size())
        {
            return value;
        }
    }
    catch (const std::exception &)
    {
        // Игнорируем исключение и сообщаем об неизвестных данных ниже.
    }
    // Если ни переменной, ни числа — неизвестный токен.
    throw exc::unknown_data(token);
}

// Командные заглушки: используются только для регистрации сигнатур в синтаксисе.
auto AlgebraEngine::cmd_set(std::string, std::string) -> std::string { return {}; }
auto AlgebraEngine::cmd_pow(std::string, std::string, std::string) -> std::string { return {}; }
auto AlgebraEngine::cmd_sum(std::string, std::string, std::string) -> std::string { return {}; }
auto AlgebraEngine::cmd_out(std::string, std::string) -> std::string { return {}; }

// Заполняем таблицу синтаксиса доступными командами.
auto AlgebraEngine::init_syntax() -> void
{
    // Каждая команда регистрируется по имени и сигнатуре.
    table.add_command("SET", &cmd_set);
    table.add_command("POW", &cmd_pow);
    table.add_command("SUM", &cmd_sum);
    table.add_command("OUT", &cmd_out);
}
