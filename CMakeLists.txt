# Минимальная версия CMake для проекта.
cmake_minimum_required(VERSION 3.15)

# Описание проекта и требуемого языка.
project(MATHNEW VERSION 0.2.0 LANGUAGES CXX)

# Включаем стандарт C++17.
set(CMAKE_CXX_STANDARD 17)
# Требуем минимум C++17.
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Отключаем нестандартные расширения компилятора.
set(CMAKE_CXX_EXTENSIONS OFF)

# Заголовочная "библиотека" для общих include-путей.
add_library(mathnew_headers INTERFACE)
# Добавляем каталоги с заголовками.
target_include_directories(mathnew_headers INTERFACE
    ${PROJECT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/interface
    ${PROJECT_SOURCE_DIR}/algebra
)

# Библиотека с основной логикой движка.
add_library(mathnew_core algebra/engine.cpp)
target_link_libraries(mathnew_core PUBLIC mathnew_headers)

# Основной исполняемый файл.
add_executable(mathnew_app main.cpp)
# Подключаем include-пути к приложению.
target_link_libraries(mathnew_app PRIVATE mathnew_core)
