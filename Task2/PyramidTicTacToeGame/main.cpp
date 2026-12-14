#include "PyramidBoard.h"
#include "PyramidUI.h"

int main() {
    auto ui = std::make_shared<PyramidUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();

    return 0;
}
