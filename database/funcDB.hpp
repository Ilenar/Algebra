// Простая "база функций": хранит функции по имени и сигнатуре.
#ifndef FUNCDB_HPP
#define FUNCDB_HPP

// Стандартные библиотеки для контейнеров, функций и утилит.
#include <string>
#include <map>
#include <functional>
#include <variant>
#include <iostream>
#include <tuple>
#include <stdexcept>
#include <vector>
#include <list>
#include <utility>
#include <algorithm>
// Параметры и типы.
#include "paramsDB.hpp"
#include "../Types.hpp"
// Доменные исключения и утилиты сигнатур.
#include "algebra/exception.hpp"
#include "interface/tool.hpp"

namespace db
{

    // Обертка над функцией с параметрами Param.
    class Func
    {
    public:
        // Тип хранимой функции: принимает вектор Param и возвращает Param.
        using SupportFunc = std::function<Param(std::vector<Param> &&)>;
        template <typename F>
        // Конструктор: принимает функцию и менеджер конвертации аргументов.
        Func(F func, ParamsManager &manager)
        {
            using SignaruteFunc = decltype(func);
            using Info = tool::DecompozeFunc<SignaruteFunc>;
            Info info;
            constexpr size_t arity = info.arg_count;
            // Оборачиваем исходную функцию в унифицированный интерфейс.
            func_ = [func = std::move(func), manager](std::vector<Param> &&params) -> Param // не очень удачное решение с менеджером, но может быть важно состояние
            {
                using ReturnType = typename Info::return_type;
                // Ветка без аргументов.
                if constexpr (arity == 0)
                {
                    // Отдельно обрабатываем void-возврат.
                    if constexpr (std::is_same_v<void, ReturnType>)
                    {
                        func();
                        return Param(); // Возвращаем пустой Param для void функций
                    }
                    else
                    {
                        // Оборачиваем возвращаемое значение в Param.
                        return Param(func());
                    }
                }
                else
                {
                    // Функция с аргументами
                    using ArgsTuple = typename Info::args_tuple;

                    // Конвертируем Params в кортеж нужных типов.
                    auto args_tuple = manager.convert_params<ArgsTuple>(params);
                    // Отдельно обрабатываем void-возврат.
                    if constexpr (std::is_same_v<void, ReturnType>)
                    {
                        std::apply(func, args_tuple);
                        return Param(); // Возвращаем пустой Param для void функций
                    }
                    else
                    {
                        // Вызываем функцию и оборачиваем результат.
                        auto result = std::apply(func, args_tuple);
                        return Param(std::move(result));
                    }
                }
            };
        }
        // Деструктор по умолчанию.
        ~Func() {};
        template <typename... Args>
        // Выполняет функцию, передавая аргументы.
        auto execute(Args &&...args) -> Param
        {
            // Пробрасываем аргументы в хранимый std::function.
            return func_(std::forward<Args>(args)...);
        }

    private:
        // Хранимое универсальное представление функции.
        SupportFunc func_;
    };

    // Контейнер функций по имени и сигнатуре.
    class FuncContainer
    {
    public:
        // Тип имени функции.
        using Name = std::string;
        // Сигнатура как список кодов типов.
        using Signature = std::vector<type::Type>;
        // Ключ поиска: имя + сигнатура.
        using FunctionKey = std::pair<std::string, Signature>; //переделать, добавить поиск по сигнатурам
        // Возвращает функцию по имени и сигнатуре или кидает исключение.
        auto get(const Name &name, Signature signature) -> Func
        {
            // Формируем ключ поиска.
            FunctionKey key(name, signature);
            auto it = Funcs.find(key);
            if (it == Funcs.end())
            {
                // Если функция не найдена, сообщаем об ошибке.
                throw exc::func_not_found(name); // исправить
            }
            // Возвращаем копию найденной функции.
            Func f = it->second;
            return f;
        }
        template <typename _F>
        // Регистрирует функцию с именем, сигнатурой и менеджером конвертации.
        auto set(Name name, _F func, Signature signature, ParamsManager &manager) -> void // manager -> shared_ptr
        {
            FunctionKey key(name, signature);
            // Создаем Func-обертку и кладем в контейнер.
            Funcs.insert_or_assign(std::move(key), Func(func, manager));
        }

    private:
        // Основное хранилище функций.
        std::map<FunctionKey, Func> Funcs;
    };
}
// Конец заголовка базы функций.
#endif
