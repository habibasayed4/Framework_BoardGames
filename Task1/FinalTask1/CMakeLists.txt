cmake_minimum_required(VERSION 4.3)
project(FinalTask1)

set(CMAKE_CXX_STANDARD 20)
set(T2 ${CMAKE_CURRENT_SOURCE_DIR}/../../Task2/WordTicTacToe_FiveByFive)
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
        ${T2}/FiveByFiveBoard.h
        ${T2}/FiveByFiveBoard.cpp
        ${T2}/FiveByFiveConsoleUI.cpp
        ${T2}/WordBoard.cpp
        ${T2}/WordConsoleUI.cpp

)
target_include_directories(FinalTask1 PRIVATE
        ${T2}
        ${CMAKE_CURRENT_SOURCE_DIR}
)
configure_file(${T2}/dic.txt ${CMAKE_CURRENT_BINARY_DIR}/dic.txt COPYONLY)
