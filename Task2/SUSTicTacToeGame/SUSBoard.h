#pragma once
#include "BoardGame_Framework.h"

class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    int scores[2] = { 0, 0 };

    static char normalize_symbol(char c);
    static int player_index(char sym);

    bool line_is_sus(int r1, int c1, int r2, int c2, int r3, int c3) const;
    int count_sus_through(int x, int y) const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_lose(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    bool undo_move(const bgf::Move<char>& move) override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score(char symbol) const;
};
