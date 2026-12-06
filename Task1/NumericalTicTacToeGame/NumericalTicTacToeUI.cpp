#include "NumericalTicTacToeUI.h"

NumericalTicTacToeUI::NumericalTicTacToeUI() : bgf::ConsoleUI<int>(3) {}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalTicTacToeUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<int>>, 2> players;
    const int symbols[2] = { 1, 2 };
    const char* labels[2] = { "Player 1 (odd)", "Player 2 (even)" };

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM)
            players[i] = std::make_shared<bgf::RandomPlayer<int>>(name, symbols[i]);
        else
            players[i] = std::make_shared<bgf::Player<int>>(name, symbols[i], bgf::PlayerType::HUMAN);
    }
    return players;
}

std::optional<bgf::Move<int>> NumericalTicTacToeUI::get_human_move(const bgf::Player<int>& p) {
    const char* parity = (p.get_symbol() % 2 == 1) ? "odd (1,3,5,7,9)" : "even (2,4,6,8)";
    int x, y, number;
    std::cout << p.get_name() << " - use " << parity
              << "\nEnter row col number: ";
    if (!(std::cin >> x >> y >> number)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<int>(x, y, number);
}