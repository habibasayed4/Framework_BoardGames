#include "FourByFourUI.h"
#include <iostream>

FourByFourUI::FourByFourUI(int cell_width)
    : bgf::ConsoleUI<char>(cell_width) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    display_message("Welcome to 4x4 Tic-Tac-Toe! (Move one token 1 step horizontally or vertically)");

    for (int i = 0; i < 2; ++i) {
        char symbol = (i == 0) ? 'X' : 'O';
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbol + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol, type);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> FourByFourUI::get_human_move(const bgf::Player<char>& player) {
    int from_x, from_y, to_x, to_y;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter from_row from_col to_row to_col: ";

    if (std::cin >> from_x >> from_y >> to_x >> to_y) {
        return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
    }

    std::cin.clear();
    std::cin.ignore(10000, '\n');
    return std::nullopt;
}
