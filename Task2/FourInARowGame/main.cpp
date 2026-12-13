#include <iostream>
#include <memory>
#include "FourInARowBoard.h"
#include "FourInARowUI.h"


void FourInARowRunner() {
    auto board   = std::make_shared<FourInARowBoard>();
    auto ui      = std::make_shared<FourInARowUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
int main() {

    FourInARowRunner();
    return 0;
}