cmake_minimum_required(VERSION 3.16)

project(UP_2 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Поиск компонентов Qt
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui Widgets Test)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui Widgets Test)

# --- 1. Общая графическая библиотека (Ядро проекта) ---
# Мы собираем виджет графика отдельно, чтобы его могли использовать И приложение, И тесты
add_library(UP_2_Core STATIC
    plotwidget.h
    plotwidget.cpp
)

target_link_libraries(UP_2_Core PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
)

# --- 2. Главное исполняемое приложение ---
# Сюда входят ТОЛЬКО интерфейс окна и основной main.cpp
add_executable(UP_2
    main.cpp
    mainwindow.h
    mainwindow.cpp
)

target_link_libraries(UP_2 PRIVATE
    UP_2_Core                 # Подключаем наше ядро графика
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
)

# --- 3. Юнит-тесты (Пункт 15) ---
# Сюда входит ТОЛЬКО тестовый main.cpp, который тестирует код из библиотеки
add_executable(UP_2_Tests
    test_main.cpp
)

target_link_libraries(UP_2_Tests PRIVATE
    UP_2_Core                 # Подключаем то же самое ядро графика для тестов
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Test
)
