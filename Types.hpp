// Заголовок с базовыми типами, используемыми в "базе функций".
#ifndef TYPES_HPP
#define TYPES_HPP

namespace type
{
    // Базовый перечень поддерживаемых типов.
    enum class Type
    {
        // Число с плавающей точкой.
        Float = 0,
        // Строковый тип.
        String = 1
    };
}

// Конец заголовка типов.
#endif // TYPES_HPP
