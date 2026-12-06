cmake_minimum_required(VERSION 4.4)
project(repo)

set(CMAKE_CXX_STANDARD 20)

add_executable(
        repo
        main.cpp
        NumericalTicTacToeBoard.h
        NumericalTicTacToeBoard.cpp
        NumericalTicTacToeUI.cpp
        NumericalTicTacToeUI.h
        BoardGame_Framework.h
)
