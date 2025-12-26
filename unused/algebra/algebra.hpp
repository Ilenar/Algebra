// Учебные арифметические операции (не используются в основной сборке).
#ifndef ALGEBRA_HPP
#define ALGEBRA_HPP

// Исключения и стандартные контейнеры.
#include "algebra/exception.hpp"
#include <vector>

namespace alg
{

    template <typename T>
    // Инкремент значения (универсально для поддерживаемых типов).
    auto inc(T t) -> T;

    // Скаляры
    template <typename T>
    // Сложение двух скаляров.
    auto sum(const T t1, const T t2) -> T;

    template <typename T>
    // Вычитание двух скаляров.
    auto sub(const T t1, const T t2) -> T;

    template <typename T>
    // Умножение двух скаляров.
    auto mul(const T t1, const T t2) -> T;

    template <typename T>
    // Возведение скаляра в степень n.
    auto pow(const T t, std::size_t n) -> T;
} //namespace alg

template <typename T>
auto alg::inc(T t) -> T
{
    // Префиксный инкремент возвращает обновленное значение.
    return ++t;
}
// Реализации для скаляров

template <typename T>
auto alg::sum(const T t1, const T t2) -> T
{
    // Прямая операция сложения.
    return t1 + t2;
}

template <typename T>
auto alg::sub(const T t1, const T t2) -> T
{
    // Прямая операция вычитания.
    return t1 - t2;
}

template <typename T>
auto alg::mul(const T t1, const T t2) -> T
{
    // Прямая операция умножения.
    return t1 * t2;
}

template <typename T>
auto alg::pow(const T t, std::size_t n) -> T
{
    // Нулевая степень: возвращаем единицу соответствующего типа.
    if (n == 0)
    {
        return T(1);
    }
    // Стартовое значение результата.
    T r = t;
    // Умножаем t на себя n-1 раз.
    for (std::size_t i = 1; i < n; ++i)
    {
        r = r * t;
    }
    // Итоговая степень.
    return r;
}

// Конец заголовка учебной алгебры.
#endif //ALGEBRA_HPP
