cmake_minimum_required(VERSION 4.4)
project(SUSTicTacToeGame)

set(CMAKE_CXX_STANDARD 20)

add_executable(
        SUSTicTacToeGame main.cpp
        SUSBoard.cpp
        SUSBoard.h
        SUSUI.cpp
        SUSUI.h
        BoardGame_Framework.h
)
