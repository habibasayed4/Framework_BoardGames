#pragma once
#include "BoardGame_Framework.h"
#include <memory>
#include <vector>

class NumericalTicTacToeBoard : public bgf::Board<int> {
private:
    bool usedNumbers[10];
    int  nextParity;
    bool is_number_available(int number) const;
    bool check_line_sum() const;

public:
    NumericalTicTacToeBoard();
    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
    std::unique_ptr<bgf::Board<int>> clone() const override;
};