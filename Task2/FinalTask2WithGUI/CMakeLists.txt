cmake_minimum_required(VERSION 4.3)
project(Task2)

set(CMAKE_CXX_STANDARD 20)

# ---- Qt (works with Qt 6 or Qt 5). In CLion set CMAKE_PREFIX_PATH to your Qt kit,
#      e.g.  -DCMAKE_PREFIX_PATH=C:/Qt/6.7.2/mingw_64
set(CMAKE_AUTOMOC ON)
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(FinalTask2
        main.cpp
        Runner.h 
        Runner.cpp
        MisereTicTacToeBoard.cpp 
        MisereTicTacToeBoard.h
        MisereTicTacToeUI.cpp
        MisereTicTacToeUI.h
        InfinityTicTacToeBoard.cpp
        InfinityTicTacToeBoard.h
        InfinityTicTacToeUI.cpp
        InfinityTicTacToeUI.h
        DiamondTicTacToeBoard.cpp
        DiamondTicTacToeBoard.h
        DiamondTicTacToeUI.cpp
        DiamondTicTacToeUI.h
        FiveByFiveBoard.cpp
        FiveByFiveBoard.h
        FiveByFiveConsoleUI.cpp
        FiveByFiveConsoleUI.h
        FourInARowBoard.cpp
        FourInARowBoard.h
        FourInARowUI.h
        FourInARowUI.cpp
        PyramidBoard.cpp
        PyramidBoard.h
        PyramidUI.cpp
        PyramidUI.h
        SUSBoard.cpp
        SUSBoard.h
        SUSUI.cpp
        SUSUI.h
        WordBoard.cpp
        WordBoard.h
        WordConsoleUI.cpp
        WordConsoleUI.h
        MemoryTicTacToeBoard.cpp
        MemoryTicTacToeBoard.h
        MemoryTicTacToeUI.cpp
        MemoryTicTacToeUI.h
        NumericalTicTacToeBoard.cpp
        NumericalTicTacToeBoard.h
        NumericalTicTacToeUI.cpp
        NumericalTicTacToeUI.h

        # Qt GUI
        GameSession.cpp
        GameSession.h
        BoardView.cpp
        BoardView.h
        PlayerSetupDialog.cpp
        PlayerSetupDialog.h
        GameWindow.cpp
        GameWindow.h
        MainWindow.cpp
        MainWindow.h
        Theme.h
)

target_link_libraries(FinalTask2 PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# WordBoard loads "dic.txt" from the working directory: copy it next to the executable if it exists
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/dic.txt)
    add_custom_command(TARGET FinalTask2 POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_CURRENT_SOURCE_DIR}/dic.txt $<TARGET_FILE_DIR:FinalTask2>/dic.txt)
endif()
