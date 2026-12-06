#pragma once
#include "BoardGame_Framework.h"
using namespace std;
class MemoryTicTacToe : public bgf::Board<char> {
public:
    MemoryTicTacToe();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    vector<vector<char>> get_display_matrix() const override; 

};


    