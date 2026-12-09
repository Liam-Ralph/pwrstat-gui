cmake_minimum_required(VERSION 3.25)
project(git-loc-history VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Core Gui Widgets Charts REQUIRED)
qt_standard_project_setup()

qt_add_executable(pwrstat-gui
    src/pwrstat-gui.cpp
    src/constants.hpp
    src/constants.cpp
    src/mainwindow.hpp
    src/mainwindow.cpp
    src/infowindow.hpp
    src/infowindow.cpp
)

target_link_libraries(
    pwrstat-gui PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Charts
)
