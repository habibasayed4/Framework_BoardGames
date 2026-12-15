#pragma once
#include "BoardGame_Framework.h"

class Diamondboard : public bgf::Board<char>
{
private:
    static const char BLANK = ' ';
    static char normalize_symbol(char c);
    bool has_line_in_direction(char sym, int length, int dx, int dy) const;

public:
    Diamondboard();
    bool update_board(const bgf::Move<char> &move) override;
    bool is_win(const bgf::Player<char> &player) const override;
    bool is_draw(const bgf::Player<char> &player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
