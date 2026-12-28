cmake_minimum_required(VERSION 3.16)
project(BoardGameSuiteGUI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

add_executable(BoardGameSuiteGUI
    gui_main.cpp
    GameSuiteGUI.h
    GameSuiteGUI.cpp
    BoardGame_Framework.h
    XO_Game.cpp
    SUS_Game.cpp
    FourInARow.cpp
    FiveByFive_XO.cpp
    Word_XO.cpp
    Misere_XO.cpp
    Diamond_XO.cpp
    FourByFour_XO.cpp
    Pyramid_XO.cpp
    Obstacle_XO_Game.cpp
    Memory_XO.cpp
    Ultimate_XO.cpp
)

target_link_libraries(BoardGameSuiteGUI PRIVATE Qt6::Widgets)