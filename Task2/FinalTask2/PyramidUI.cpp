#include "PyramidUI.h"
#include <iomanip>
#include <iostream>

PyramidUI::PyramidUI(int cell_width)
    : bgf::ConsoleUI<char>(cell_width) {
}

void PyramidUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j) {
        std::cout << std::setw(cell_width + 2) << j;
    }
    std::cout << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << "  ";
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] == '#') {
                std::cout << std::string(cell_width + 2, ' ');
            }
            else {
                std::cout << "[" << std::setw(cell_width) << matrix[i][j] << "]";
            }
        }
        std::cout << "\n";
    }
    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> PyramidUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    display_message("Welcome to Pyramid Tic-Tac-Toe!");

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

std::optional<bgf::Move<char>> PyramidUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (valid cells: (0,2), (1,1..3), (2,0..4)): ";

    if (std::cin >> x >> y) {
        return bgf::Move<char>(x, y, player.get_symbol());
    }

    std::cin.clear();
    std::cin.ignore(10000, '\n');
    return std::nullopt;
}
