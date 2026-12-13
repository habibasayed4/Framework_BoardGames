cmake_minimum_required(VERSION 4.4)
project(WordTicTacToe_FiveByFive)

set(CMAKE_CXX_STANDARD 20)

add_executable(WordTicTacToe_FiveByFive
        FiveByFiveBoard.h
        FiveByFiveBoard.cpp
)

target_include_directories(WordTicTacToe_FiveByFive PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../../Task1/FinalTask1
)