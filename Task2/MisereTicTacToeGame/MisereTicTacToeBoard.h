#pragma once
#include "BoardGame_Framework.h"
using namespace std;
class Misereboard : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';
    bool has_three_in_line(char sym) const;
    static char normalize_symbol(char c);

public:
    Misereboard();
    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_lose(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    bool undo_move(const bgf::Move<char> &move) override; // AI

    std::unique_ptr<bgf::Board<char>> clone() const override; // AI

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; // AI
};
