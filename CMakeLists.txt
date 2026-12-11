cmake_minimum_required(VERSION 4.3)
project(CS213_2026_Assignment3)

set(CMAKE_CXX_STANDARD 17)

include_directories(.)

add_executable(CS213_2026_Assignment3
        BoardGame_Framework.h
        main.cpp
        Obstacle_XO_Game.cpp
        Obstacle_XO_Game.h
        XO-Windows.cpp
        XO_Game.cpp
        XO_Game.h
        4x4_Tic-Tac-Toe.h
        4x4_Tic-Tac-Toe.h
        4x4_Tic-Tac-Toe.cpp
        4x4_Tic-Tac-Toe.cpp
        Pyramid_Tic_Tac_Toe.h
        Pyramid_Tic_Tac_Toe.h
        Pyramid_Tic_Tac_Toe.cpp
        Pyramid_Tic_Tac_Toe.cpp)
