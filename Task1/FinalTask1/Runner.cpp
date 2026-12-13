#include "Runner.h"
#include "NumericalTicTacToeBoard.h"
#include "NumericalTicTacToeUI.h"
#include "MemoryTicTacToeBoard.h"
#include "MemoryTicTacToeUI.h"
#include "../../Task2/WordTicTacToe_FiveByFive/FiveByFiveBoard.h"
#include "../../Task2/WordTicTacToe_FiveByFive/FiveByFiveConsoleUI.h"
#include "../../Task2/WordTicTacToe_FiveByFive/WordConsoleUI.h"
#include "../../Task2/WordTicTacToe_FiveByFive/WordBoard.h"

void Runner::NumericalTicTacToeRunner() {
    auto ui      = std::make_shared<NumericalTicTacToeUI>();
    auto board   = std::make_shared<NumericalTicTacToeBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();
}

void Runner::MemoryTicTacToeRunner() {
    auto board   = std::make_shared<MemoryTicTacToeBoard>();
    auto ui      = std::make_shared<MemoryTicTacToeUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Runner :: FiveByFiveRunner() {
    auto board   = std::make_shared<FiveByFiveBoard>();
    auto ui      = std::make_shared<FiveByFiveConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Runner::WordTicTacToeRunner() {
    auto board   = std::make_shared<WordBoard>();
    auto ui      = std::make_shared<WordConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}