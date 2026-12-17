#include "FourInARowBoard.h"
#include <cctype>
#include <memory>
#include <vector>

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

char FourInARowBoard::normalize_symbol(char c) {
    return static_cast<char>(
        std::toupper(static_cast<unsigned char>(c))
    );
}

int FourInARowBoard::lowest_empty_row(int col) const {
    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][col] == BLANK) {
            return r;
        }
    }
    return -1;
}

bool FourInARowBoard::has_four(char sym) const {
    // right, down, down-right, down-left
    const int dr[4] = { 0, 1, 1, 1 };
    const int dc[4] = { 1, 0, 1, -1 };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            for (int d = 0; d < 4; ++d) {

                int endR = r + 3 * dr[d];
                int endC = c + 3 * dc[d];
                if (!in_bounds(endR, endC)) {
                    continue;
                }

                bool all_same = true;
                for (int k = 0; k < 4; ++k) {
                    if (board[r + k * dr[d]][c + k * dc[d]] != sym) {
                        all_same = false;
                        break;
                    }
                }

                if (all_same) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = normalize_symbol(move.get_symbol());

    if (col < 0 || col >= columns) {
        return false;
    }

    if (sym != 'X' && sym != 'O') {
        return false;
    }

    int row = lowest_empty_row(col);
    if (row == -1) {
        return false;   // column is full
    }

    board[row][col] = sym;
    ++n_moves;

    return true;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    return has_four(normalize_symbol(player.get_symbol()));
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return !is_win(player) && n_moves >= rows * columns;
}


std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    char sym = normalize_symbol(symbol);

    for (int c = 0; c < columns; ++c) {
        int row = lowest_empty_row(c);
        if (row != -1) {
            moves.emplace_back(row, c, sym);
        }
    }

    return moves;
}
