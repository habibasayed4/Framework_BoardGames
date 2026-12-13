#include <iostream>
#include <memory>
#include "SUSUI.h"
#include "SUSBoard.h"


void SUSRunner() {
    auto board   = std::make_shared<SUSBoard>();
    auto ui      = std::make_shared<SUSUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
int main() {

    SUSRunner();

    return 0;
}