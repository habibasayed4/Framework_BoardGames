#include "MisereTicTacToeBoard.h"
#include "MisereTicTacToeUI.h"
#include "BoardGame_Framework.h"
MisereUI *test = nullptr;
int main()
{
    auto board = std::make_shared<Misereboard>();
    auto ui = std::make_shared<MisereUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);

    engine.run();

    return 0;
}