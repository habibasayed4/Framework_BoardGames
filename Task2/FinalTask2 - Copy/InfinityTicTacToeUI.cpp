#include "InfinityTicTacToeUI.h"
#include <iostream>
#include <limits>

InfinityUI::InfinityUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityUI::setup_players()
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
std::optional<bgf::Move<char>> InfinityUI::get_human_move(const bgf::Player<char> &player)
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