#include "DiamondTicTacToeUI.h"
#include <iostream>
#include <limits>

DiamondUI::DiamondUI() : bgf::ConsoleUI<char>(5) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbol[2] = {'X', 'O'};
    const char *labels[2] = {"Player 1", "Player 2"};
    for (int i = 0; i < 2; i++)
    {
        std::string name = this->prompt_player_name(labels[i]);
        bgf::PlayerType type = this->prompt_player_type(labels[i]);
        if (type == bgf::PlayerType::RANDOM)
        {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbol[i]);
        }
        else
        {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbol[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}
std::optional<bgf::Move<char>> DiamondUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and column): ";
    if (!(std::cin >> x >> y))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}

void DiamondUI::display_board_matrix(const std::vector<std::vector<char>> &matrix) const
{
    for (int row = 0; row <= 8; row++)
    {
        for (int col = -4; col <= 4; col++)
        {
            int sum = row + col;

            if (sum % 2 != 0)
            {
                std::cout << "     ";
                continue;
            }

            int i = sum / 2;
            int j = 4 - (row - col) / 2;

            if (i >= 0 && i < 5 && j >= 0 && j < 5)
            {
                char symbol = matrix[i][j];

                std::cout << "[" << symbol << "]";
            }
            else
            {
                std::cout << "   ";
            }
        }

        std::cout << "\n";
    }
}
