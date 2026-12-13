cmake_minimum_required(VERSION 4.3)
project(Task2)

set(CMAKE_CXX_STANDARD 20)

add_executable(MisereTicTacToeGame
        main.cpp
        MisereTicTacToeBoard.cpp
        MisereTicTacToeBoard.h
        MisereTicTacToeUI.cpp
        MisereTicTacToeUI.h
)
