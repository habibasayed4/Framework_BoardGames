#include "FourByFourBoard.h"
#include <cctype>
#include <cmath>

namespace {
    constexpr char EMPTY_CELL = ' ';
}

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, EMPTY_CELL) {
    board[0] = { 'O', 'X', 'O', 'X' };
    board[3] = { 'X', 'O', 'X', 'O' };
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int from_x = *move.get_from_x();
    int from_y = *move.get_from_y();
    int to_x = move.get_x();
    int to_y = move.get_y();
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;
    if (sym != 'X' && sym != 'O') return false;

    if (board[from_x][from_y] != sym) return false;
    if (board[to_x][to_y] != EMPTY_CELL) return false;

    int dx = std::abs(to_x - from_x);
    int dy = std::abs(to_y - from_y);
    if (dx + dy != 1) return false;

    board[from_x][from_y] = EMPTY_CELL;
    board[to_x][to_y] = sym;
    ++n_moves;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(player.get_symbol())));

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j <= 1; ++j) {
            if (board[i][j] == sym && board[i][j + 1] == sym && board[i][j + 2] == sym) {
                return true;
            }
        }
    }

    for (int j = 0; j < 4; ++j) {
        for (int i = 0; i <= 1; ++i) {
            if (board[i][j] == sym && board[i + 1][j] == sym && board[i + 2][j] == sym) {
                return true;
            }
        }
    }

    for (int i = 0; i <= 1; ++i) {
        for (int j = 0; j <= 1; ++j) {
            if (board[i][j] == sym && board[i + 1][j + 1] == sym && board[i + 2][j + 2] == sym) {
                return true;
            }
            if (board[i][j + 2] == sym && board[i + 1][j + 1] == sym && board[i + 2][j] == sym) {
                return true;
            }
        }
    }

    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    return get_valid_moves(player.get_symbol()).empty();
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    char sym = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)));

    const int dirs[4][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == sym) {
                for (const auto& d : dirs) {
                    int nx = i + d[0];
                    int ny = j + d[1];
                    if (in_bounds(nx, ny) && board[nx][ny] == EMPTY_CELL) {
                        moves.emplace_back(nx, ny, sym, i, j);
                    }
                }
            }
        }
    }
    return moves;
}
