cmake_minimum_required(VERSION 4.4)
project(FourInARowGame)

set(CMAKE_CXX_STANDARD 20)

add_executable(FourInARowGame main.cpp
FourInARowBoard.cpp
FourInARowBoard.h
FourInARowUI.h
FourInARowUI.cpp
BoardGame_Framework.h)
