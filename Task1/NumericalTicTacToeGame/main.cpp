#include "NumericalTicTacToeBoard.h"
#include "NumericalTicTacToeUI.h"


void NumericalTicTacToeRunner(){
    auto ui      = std::make_shared<NumericalTicTacToeUI>();
    auto board   = std::make_shared<NumericalTicTacToeBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();
}
int main() {
    NumericalTicTacToeRunner();
    return 0;
}