cmake_minimum_required(VERSION 3.11)

project(like-anki)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON) 
set(CMAKE_INCLUDE_CURRENT_DIR ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

qt_add_executable(like-anki
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
    src/controller.cpp
    src/controller.h
    src/deck.cpp
    src/deck.h
    src/card.h
    src/parser.cpp
    src/parser.h
    src/json.cpp
    src/json.h
    src/json_builder.cpp
    src/json_builder.h
    resources/res.qrc
)

target_link_libraries(like-anki PRIVATE
    Qt6::Core
    Qt6::Widgets
)

target_include_directories(like-anki PRIVATE src)
