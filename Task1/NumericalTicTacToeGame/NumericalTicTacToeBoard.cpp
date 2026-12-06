#include "NumericalTicTacToeBoard.h"
#include <vector>
bool NumericalTicTacToeBoard:: is_number_available(int number) const {
    if ((number>0 and number<10) and usedNumbers[number]==false ) {
        return true;
    }
    return false;
}

bool NumericalTicTacToeBoard:: check_line_sum() const {
    for (int i=0; i<3; i++) {
        int sum=0,count=0;
        for (int j=0; j<3; j++) {
            sum += board[i][j];
            if (board[i][j]!=0) count++;
        }
        if(sum==15 and count==3) {
            return true;
        }
    }
    for (int i=0; i<3; i++) {
        int sum=0,count=0;
        for (int j=0; j<3; j++) {
            sum += board[j][i];
            if (board[j][i]!=0) count++;
        }
        if(sum==15 and count==3) {
            return true;
        }
    }
    int sum=0,count=0;
    for (int i=0; i<3; i++) {
        sum += board[i][i];
        if (board[i][i]!=0) count++;
    }
    if(sum==15 and count==3) {
        return true;
    }

    int sum2 =0,count2=0;
    for (int i=0; i<3; i++) {
        sum2 += board[i][2-i];
        if (board[i][2-i]!=0) count2++;
    }
    if(sum2==15 and count2==3) {
        return true;
    }
    return false;

}

NumericalTicTacToeBoard:: NumericalTicTacToeBoard()
  :bgf::Board<int>(3,3,0),usedNumbers{},nextParity(1) {

}

bool NumericalTicTacToeBoard:: update_board(const bgf::Move<int>& move)  {
    int x = move.get_x();
    int y = move.get_y();
    int symbol = move.get_symbol();
    if (!in_bounds(x,y) or board[x][y]!=0 or !is_number_available(symbol) or nextParity != symbol%2) {
        return false;
    }
    board[x][y] = symbol;
    usedNumbers[symbol] = true;
    nextParity = !nextParity;
    n_moves += 1;
    return true;

}

bool NumericalTicTacToeBoard:: undo_move(const bgf::Move<int>& move)  {
    int x = move.get_x();
    int y = move.get_y();
    int symbol = move.get_symbol();
    if (!in_bounds(x,y) or board[x][y] != symbol) {
        return false;
    }
    board[x][y] = 0;
    usedNumbers[symbol] = false;
    nextParity = !nextParity;
    n_moves -= 1;
    return true;

}
bool NumericalTicTacToeBoard:: is_win(const bgf::Player<int>& player) const  {
    return check_line_sum();
}

bool NumericalTicTacToeBoard:: is_draw(const bgf::Player<int>& player) const {
    return (n_moves==9 and !check_line_sum());
}
// symbol of player
std::vector<bgf::Move<int>> NumericalTicTacToeBoard:: get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    for (int i=0; i<3; i++) {
        for (int j=0; j<3; j++) {
            if (board[i][j]!=0) continue;
            for (int k=1; k<10; k++) {
                if (is_number_available(k) and k%2 == symbol%2 ) {
                    moves.push_back(bgf::Move<int>(i,j,k));
                }
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<int>> NumericalTicTacToeBoard:: clone() const  {
    return std::make_unique<NumericalTicTacToeBoard>(*this);
}