#include "DiamondTicTacToeBoard.h"
#include "DiamondTicTacToeUI.h"
#include "BoardGame_Framework.h"
DiamondUI *test = nullptr;
int main()
{
    auto board = std::make_shared<Diamondboard>();
    auto ui = std::make_shared<DiamondUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);

    engine.run();

    return 0;
}