#pragma once
#include "BoardGame_Framework.h"
using namespace std;
class DiamondUI : public bgf::ConsoleUI<char>
{
public:
    DiamondUI();
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    void display_board_matrix(const vector<vector<char>> &matrix) const override;
};