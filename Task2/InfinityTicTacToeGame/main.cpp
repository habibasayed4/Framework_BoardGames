#include "InfinityTicTacToeBoard.h"
#include "InfinityTicTacToeUI.h"
#include "BoardGame_Framework.h"


void InfinityTicTacToeRunner() {
    auto board = std::make_shared<Infinityboard>();
    auto ui = std::make_shared<InfinityUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);

    engine.run();
}

int main()
{
    InfinityTicTacToeRunner();
    return 0;
}