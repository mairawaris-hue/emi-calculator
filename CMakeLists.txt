cmake_minimum_required(VERSION 3.16)
project(emi-calculator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Core Gui Widgets REQUIRED)

add_executable(emi-calculator
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
    src/emicalculator.cpp
    src/emicalculator.h
)

target_link_libraries(emi-calculator
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
)
