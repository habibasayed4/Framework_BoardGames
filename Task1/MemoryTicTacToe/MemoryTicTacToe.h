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

}
class MemoryTicTacToeUI : public bgf::ConsoleUI<char> {
public:
    MemoryTicTacToeUI();
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;

};

    