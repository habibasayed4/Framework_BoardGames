#ifndef FIVE_BY_FIVE_H
#define FIVE_BY_FIVE_H
#include "BoardGame_Framework.h"
#include <vector>
class FiveByFiveBoard : public bgf::Board<char> {
private:
    int xScore = 0;
    int oScore = 0;
    int  count_sequences(char symbol)const ;
    void count_all_sequences();
    bool is_full() const;
public:
    FiveByFiveBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    int get_score(char symbol) const;
};

#endif