cmake_minimum_required(VERSION 3.16)
project(truckersmp-qt VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Гарантируем, что все русские строки в исходниках компилируются строго в UTF-8
add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(truckersmp-qt
    main.cpp
    mainwindow.h
    mainwindow.cpp
)

target_link_libraries(truckersmp-qt PRIVATE Qt6::Widgets)
