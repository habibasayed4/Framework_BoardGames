#include "Runner.h"
#include "NumericalTicTacToeBoard.h"
#include "NumericalTicTacToeUI.h"
#include "MemoryTicTacToeBoard.h"
#include "MemoryTicTacToeUI.h"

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