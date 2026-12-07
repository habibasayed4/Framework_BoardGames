#include "BoardGame_Framework.h"
#include"MemoryTicTacToe_UI.h"
#include "MemoryTicTacToe_Board.h"
#include <memory>
#include <iostream>
using namespace std;



int main(){


    auto board = make_shared<MemoryTicTacToe>();
    auto ui = make_shared<MemoryTicTacToeUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();

    return 0;
}