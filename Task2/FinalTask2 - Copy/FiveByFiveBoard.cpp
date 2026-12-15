#include "FiveByFiveBoard.h"
#include <vector>


int FiveByFiveBoard:: count_sequences(char symbol) const {
    int count =0;
    for (int i=0; i<5; i++) {
        for (int j=0; j<5; j++) {
            if (in_bounds(i,j+2)) {
                if (board[i][j]==symbol and board[i][j+1]== symbol and board[i][j+2]==symbol) {
                    count++;
                }
            }
            if (in_bounds(i+2,j)) {
                if (board[i][j]== symbol and board[i+1][j]==symbol and board[i+2][j]==symbol) {
                    count++;
                }
            }
            if (in_bounds(i+2,j+2)) {
                if (board[i][j]== symbol and board[i+1][j+1]==symbol and board[i+2][j+2]==symbol) {
                    count++;
                }
            }
            if (in_bounds(i+2,j-2)) {
                if (board[i][j]== symbol and board[i+1][j-1]==symbol and board[i+2][j-2]==symbol) {
                    count++;
                }
            }
        }
    }
    return count;
}

void FiveByFiveBoard:: count_all_sequences() {
    xScore = count_sequences('X');
    oScore = count_sequences('O');
}
bool FiveByFiveBoard:: is_full() const {
    return n_moves == 24;
}

FiveByFiveBoard:: FiveByFiveBoard()  :bgf::Board<char>(5,5,' ')
                                      ,xScore(0),oScore(0){
    n_moves=0;
}
bool FiveByFiveBoard:: update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(x,y) or board[x][y]!=' ' or n_moves==24) {
        return false;
    }
    board[x][y] = symbol;
    n_moves++;
    count_all_sequences();
    return true;
}
bool FiveByFiveBoard:: is_win(const bgf::Player<char>& player)const {
    if (!is_full()) {
        return false;
    }
    char symbol1 = player.get_symbol();
    char symbol2 = (symbol1 == 'X' ? 'O' : 'X');
    if (get_score(symbol1)>get_score(symbol2)) {
        return true;
    }
    return false;

}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (!is_full()) return false;
    char symb1 = player.get_symbol();
    char symb2 = (symb1 == 'X') ? 'O' : 'X';
    return get_score(symb1) < get_score(symb2);
}
bool FiveByFiveBoard:: is_draw(const bgf::Player<char>& player) const{
    return (is_full() && xScore == oScore);
}
std::vector<bgf::Move<char>> FiveByFiveBoard:: get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;
    if (is_full()) {
        return moves;
    }
    for (int i=0; i<5; i++) {
        for (int j=0; j<5; j++) {
            if (board[i][j]==' ') {
                moves.push_back(bgf::Move<char>(i,j,symbol));
            }
        }
    }
    return moves;

}
std::unique_ptr<bgf::Board<char>> FiveByFiveBoard:: clone() const{
    return std::make_unique<FiveByFiveBoard>(*this);
}

int FiveByFiveBoard:: get_score(char symbol) const{
    return symbol == 'X' ? xScore : oScore;
}