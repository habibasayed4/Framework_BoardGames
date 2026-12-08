#include "MemoryTicTacToeUI.h"
#include "NumericalTicTacToeBoard.h"
#include "NumericalTicTacToeUI.h"
#include "MemoryTicTacToeBoard.h"

void NumericalTicTacToeRunner(){
    auto ui      = std::make_shared<NumericalTicTacToeUI>();
    auto board   = std::make_shared<NumericalTicTacToeBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();
}

void MemoryTicTacToeRunner(){
    auto board = make_shared<MemoryTicTacToeBoard>();
    auto ui = make_shared<MemoryTicTacToeUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
int main() {
    MemoryTicTacToeRunner();
    return 0;
}