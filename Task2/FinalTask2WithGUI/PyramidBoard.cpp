#include "PyramidBoard.h"
#include <cctype>

namespace {
    constexpr char EMPTY_CELL = ' ';
    constexpr char BLOCKED_CELL = '#';
}

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLOCKED_CELL) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (is_valid_pyramid_cell(i, j)) {
                board[i][j] = EMPTY_CELL;
            }
        }
    }
}

bool PyramidBoard::is_valid_pyramid_cell(int x, int y) const {
    if (!in_bounds(x, y)) return false;
    if (x == 0) return y == 2;
    if (x == 1) return y >= 1 && y <= 3;
    if (x == 2) return y >= 0 && y <= 4;
    return false;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!is_valid_pyramid_cell(x, y)) return false;
    if (board[x][y] != EMPTY_CELL) return false;
    if (sym != 'X' && sym != 'O') return false;

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));

    auto line_matches = [&](int x1, int y1, int x2, int y2, int x3, int y3) {
        return board[x1][y1] == sym && board[x2][y2] == sym && board[x3][y3] == sym;
    };

    if (line_matches(1, 1, 1, 2, 1, 3)) return true;
    if (line_matches(2, 0, 2, 1, 2, 2)) return true;
    if (line_matches(2, 1, 2, 2, 2, 3)) return true;
    if (line_matches(2, 2, 2, 3, 2, 4)) return true;

    if (line_matches(0, 2, 1, 2, 2, 2)) return true;

    if (line_matches(0, 2, 1, 1, 2, 0)) return true;
    if (line_matches(0, 2, 1, 3, 2, 4)) return true;

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    return n_moves >= 9;
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (is_valid_pyramid_cell(i, j) && board[i][j] == EMPTY_CELL) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
