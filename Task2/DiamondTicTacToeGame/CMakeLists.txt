cmake_minimum_required(VERSION 4.3)
project(Task2)

set(CMAKE_CXX_STANDARD 20)

add_executable(DiamondTicTacToeGame
        main.cpp
        DiamondTicTacToeBoard.cpp
        DiamondTicTacToeBoard.h
        DiamondTicTacToeUI.cpp
        DiamondTicTacToeUI.h
)
