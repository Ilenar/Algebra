// Простая "база параметров": хранит переменные и умеет конвертировать типы.
#ifndef PARAMSDB_HPP
#define PARAMSDB_HPP

// Стандартные библиотеки для строк, контейнеров, variant и утилит типов.
#include <string>
#include <unordered_map>
#include <functional>
#include <variant>
#include <iostream>
#include <tuple>
#include <stdexcept>
#include <vector>
#include <list>
#include <algorithm>
#include <type_traits>
// Доменные исключения.
#include "algebra/exception.hpp"
// Пространство имен для компонентов "базы".
namespace db
{
    // Обертка над поддерживаемыми типами параметра.
    class Param
    {
        // Список поддерживаемых типов параметров.
        using SupportType = std::variant<float, std::string>;
        // Хранилище значения (variant).
        SupportType _Value;
        // Код типа: 0 = float, 1 = std::string, -1 = неизвестно.
        int _MyType;
    public:
        template <typename T>
        // Устанавливает значение и тип по переданному значению.
        Param(T value) { set(value); }
        // Конструктор по умолчанию: пустое значение и неизвестный тип.
        Param() : _Value(), _MyType(-1) {};
        template <typename T>
        // Пытается установить значение поддерживаемого типа.
        auto set(T value) -> bool
        {
            // Ветка для float.
            if constexpr (std::is_same_v<T, float>)
            {
                _Value = value;
                _MyType = 0;
            }
            // Ветка для std::string.
            else if constexpr (std::is_same_v<T, std::string>)
            {
                _Value = value;
                _MyType = 1;
            }
            else
                // Неподдерживаемый тип.
                return false;

            // Успешная установка.
            return true;
        }
        // Возвращает значение (неконстантная версия).
        auto get() -> SupportType
        {
            // Возвращаем копию variant, без проверки типа.
            return _Value;
        }
        // Возвращает ссылку на значение (константная версия).
        auto get_ref() const -> const SupportType &
        {
            return _Value;
        }
        // Возвращает код типа (неконстантная версия).
        auto What() -> int
        {
            // Возвращаем код типа как есть.
            return _MyType;
        }
        // Возвращает значение (константная версия).
        auto get() const -> SupportType
        {
            // Константная версия возвращает копию variant.
            return _Value;
        }
        // Возвращает код типа (константная версия).
        auto What() const -> int
        {
            // Константная версия возвращает код типа.
            return _MyType;
        }
    };

    // Контейнер именованных параметров.
    class ParamsContainer
    {
        using Name = std::string;
        // Основное хранилище: имя -> параметр.
        std::unordered_map<Name, Param> Params;

    public:
        // Конструктор по умолчанию.
        ParamsContainer() {}
        // Деструктор по умолчанию.
        ~ParamsContainer() {}

        // Возвращает параметр по имени или кидает исключение, если нет.
        auto get(const Name &name) -> Param &
        {
            // Проверяем наличие ключа.
            if (Params.find(name) != Params.end())
            {
                // Возвращаем ссылку на существующий параметр.
                return Params[name];
            }
            // Ошибка при отсутствии.
            throw std::runtime_error("Variable not found");
        }
        // Возвращает параметр как строку.
        auto get_as_str(const Name &name) -> std::string
        {
            // Проверяем наличие ключа.
            if (Params.find(name) != Params.end())
            {
                // Работаем с копией параметра для чтения.
                auto param = Params[name];
                // Конвертируем по типу.
                switch (param.What())
                {
                case 0:
                    // float -> строка.
                    return std::to_string(std::get<float>(param.get()));
                    break;

                case 1:
                    // string -> строка как есть.
                    return std::get<std::string>(param.get());
                    break;

                default:
                    // Неподдерживаемый тип.
                    break;
                }
            }
            // Ошибка при отсутствии.
            throw std::runtime_error("Variable not found");
        }
        // Возвращает список параметров по именам.
        auto get_args(std::vector<std::string> args_name) -> std::vector<Param>
        {
            // Готовим массив такого же размера.
            std::vector<Param> args(args_name.size());
            int i = 0;
            // Итерируем имена и заполняем аргументы.
            for (auto &&name : args_name)
            {
                // get() кинет исключение, если параметра нет.
                args[i++] = (get(name)); // если не найденно сделать временный param()
            }
            // Возвращаем заполненный список.
            return args;
        }
        // Проверяет наличие параметра.
        auto contains(const Name &name) -> bool
        {
            // Ищем ключ в контейнере.
            if (Params.find(name) != Params.end())
            {
                return true;
            }
            // Если ключа нет, возвращаем false.
            return false;
        }
        template <typename T>
        // Устанавливает параметр, принимая Param или значение поддерживаемого типа.
        void set(const Name &name, T value)
        {
            // Если передан Param, сохраняем напрямую.
            if constexpr (std::is_same_v<T, Param>)
            {
                // Прямое сохранение готового Param.
                Params[name] = value;
            }
            else
                // Иначе строим Param из значения.
                Params[name] = Param(value);
        }

        // Удаляет параметр по имени.
        auto del(const Name &name) -> bool
        {
            // erase возвращает количество удаленных элементов.
            return Params.erase(name) > 0;
        }
    };
    // Утилиты для конвертации Param -> нужные типы (tuple).
    class ParamsManager
    {
    public:
        template <typename Tuple, size_t... Is>
        // Преобразует массив Param в Tuple нужных типов (внутренняя реализация).
        static Tuple convert_params_impl(const std::vector<Param> &params,
                                         std::index_sequence<Is...>)
        {
            // Раскрываем список индексов и конвертируем каждый Param.
            return Tuple{convert_param<typename std::tuple_element<Is, Tuple>::type>(
                params[Is])...};
        }

        template <typename Tuple>
        // Преобразует массив Param в Tuple нужных типов.
        static Tuple convert_params(const std::vector<Param> &params)
        {
            // Строим индекс-последовательность по размеру Tuple.
            constexpr size_t expected = std::tuple_size_v<Tuple>;
            if (params.size() != expected)
            {
                throw exc::wrong_arg_count("expected " + std::to_string(expected) +
                                           ", got " + std::to_string(params.size()));
            }
            return convert_params_impl<Tuple>(
                params,
                std::make_index_sequence<expected>{});
        }

    private:
        template <typename T, typename V>
        static T coerce_value(const V &value)
        {
            if constexpr (std::is_lvalue_reference_v<T>)
            {
                if constexpr (std::is_const_v<std::remove_reference_t<T>>)
                {
                    return value;
                }
                else
                {
                    throw exc::type_convert_error("Non-const reference is not supported");
                }
            }
            else
            {
                return value;
            }
        }

        template <typename T>
        // Преобразует одиночный Param в требуемый тип или кидает исключение.
        static T convert_param(const Param &p)
        {
            using CleanT = std::remove_cv_t<std::remove_reference_t<T>>;
            // Ветка для float.
            if constexpr (std::is_same_v<CleanT, float>)
            {
                // Проверяем тип и возвращаем значение.
                if (p.What() == 0)
                    return coerce_value<T>(std::get<float>(p.get_ref()));
            }
            // Ветка для std::string.
            else if constexpr (std::is_same_v<CleanT, std::string>)
            {
                // Проверяем тип и возвращаем значение.
                if (p.What() == 1)
                    return coerce_value<T>(std::get<std::string>(p.get_ref()));
            }
            // Иначе ошибка конвертации.
            throw exc::type_convert_error();
        }
    };
}
// Конец заголовка базы параметров.
#endif
