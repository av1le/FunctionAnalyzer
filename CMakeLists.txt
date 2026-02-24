cmake_minimum_required(VERSION 3.16)
project(FunctionAnalyzer VERSION 1.0.0 LANGUAGES CXX)

# Установка C++17 (обязательно!)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Автогенерация
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Путь к Qt (измените на ваш!)
set(CMAKE_PREFIX_PATH "C:/Qt/6.10.2/mingw_64")

# Поиск Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

# Определения для Windows (для математических констант)
if(WIN32)
    add_definitions(-D_USE_MATH_DEFINES)
    add_definitions(-DNOMINMAX)
endif()

# Исходные файлы
set(SOURCES
    main.cpp
    mainwindow.cpp
    mathparser.cpp
    graphwidget.cpp
    numericalmethods.cpp
)

set(HEADERS
    mainwindow.h
    mathparser.h
    graphwidget.h
    numericalmethods.h
)

# Создание exe
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Установка C++17 для цели
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)

# Линковка Qt
target_link_libraries(${PROJECT_NAME} 
    Qt6::Core 
    Qt6::Gui 
    Qt6::Widgets
)

# Установка свойств Windows
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()
