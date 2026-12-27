cmake_minimum_required(VERSION 3.16)
project(truckersmp-qt VERSION 2.0.2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
include(GNUInstallDirs)

qt_add_executable(truckersmp-qt
    main.cpp
    mainwindow.h
    mainwindow.cpp
    resources.qrc
)

target_link_libraries(truckersmp-qt PRIVATE Qt6::Widgets)

install(TARGETS truckersmp-qt
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(FILES truckersmp-qt.desktop
    DESTINATION ${CMAKE_INSTALL_DATADIR}/applications
)

install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/../truckersmp_cli/themes/default/logo1.png
    DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/256x256/apps
    RENAME truckersmp-qt.png
)
