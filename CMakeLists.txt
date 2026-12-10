# Минимальная версия CMake
cmake_minimum_required(VERSION 3.26)

# Название проекта
project(Agrarnii LANGUAGES CXX)

# Подключаем механизм скачивания зависимостей
include(FetchContent)

# Собираем статические библиотеки
set(BUILD_SHARED_LIBS OFF)

# Указываем репозиторий и версию SFML
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
)

# Загружаем библиотеку
FetchContent_MakeAvailable(SFML)

# Указываем репозиторий Dear ImGui
FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.9b
)

# Загружаем исходные файлы
FetchContent_MakeAvailable(imgui)

# Путь к исходникам Dear ImGui
set(IMGUI_DIR ${imgui_SOURCE_DIR})

# Отключаем повторный поиск SFML
set(IMGUI_SFML_FIND_SFML OFF CACHE BOOL "" FORCE)

# Указываем репозиторий адаптера
FetchContent_Declare(
    imgui-sfml
    GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
    GIT_TAG master
)

# Загружаем и подключаем адаптер
FetchContent_MakeAvailable(imgui-sfml)

# Перечисляем исходные файлы нашей игры
add_executable(Agrarnii
    main.cpp
    NPC.cpp
    characterfactory.cpp
    evil.cpp
    paladin.cpp
    player.cpp
    warrior.cpp
    wizard.cpp
)

# Используем стандарт C++17
target_compile_features(Agrarnii PRIVATE cxx_std_17)

# Подключаем графические библиотеки
target_link_libraries(Agrarnii PRIVATE
    ImGui-SFML::ImGui-SFML
)

if(MSVC)
    target_compile_options(Agrarnii PRIVATE
        /source-charset:utf-8
        /execution-charset:.1251
    )
endif()
