cmake_minimum_required(VERSION 4.4)
project(FinalTask1)

set(CMAKE_CXX_STANDARD 20)

add_executable(FinalTask1
        main.cpp

        NumericalTicTacToeBoard.cpp
        NumericalTicTacToeBoard.h
        NumericalTicTacToeUI.cpp
        NumericalTicTacToeUI.h

        MemoryTicTacToeBoard.h
        MemoryTicTacToeBoard.cpp
        MemoryTicTacToeUI.cpp
        MemoryTicTacToeUI.h

        BoardGame_Framework.h
        Menu.cpp
        Menu.h
        Runner.cpp
        Runner.h
)
