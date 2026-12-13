#include "FourInARowUI.h"
#include <iostream>
#include <limits>
using namespace std;

FourInARowUI::FourInARowUI() : bgf::ConsoleUI<char>(3) {}

optional<bgf::Move<char>> FourInARowUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter column (0-6): ";
    if (!(cin >> col)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    // the board decides the row, so x is just a placeholder
    return bgf::Move<char>(0, col, player.get_symbol());
}

array<shared_ptr<bgf::Player<char>>, 2> FourInARowUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };
    const char* labels[2] = { "Player 1", "Player 2" };

    for (int i = 0; i < 2; ++i) {
        string name = this->prompt_player_name(labels[i]);
        bgf::PlayerType type = this->prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM)
            players[i] = make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        else
            players[i] = make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
    }
    return players;
}
