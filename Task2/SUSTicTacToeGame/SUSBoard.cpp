#include "SUSBoard.h"
#include <cctype>
#include <memory>
#include <vector>

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

char SUSBoard::normalize_symbol(char c) {
    return static_cast<char>(
        std::toupper(static_cast<unsigned char>(c))
    );
}

int SUSBoard::player_index(char sym) {
    sym = normalize_symbol(sym);
    if (sym == 'S') return 0;
    if (sym == 'U') return 1;
    return -1;
}

bool SUSBoard::line_is_sus(int r1, int c1, int r2, int c2, int r3, int c3) const {
    return board[r1][c1] == 'S' &&
           board[r2][c2] == 'U' &&
           board[r3][c3] == 'S';
}

int SUSBoard::count_sus_through(int x, int y) const {
    int count = 0;

    if (line_is_sus(x, 0, x, 1, x, 2)) {
        ++count;
    }

    if (line_is_sus(0, y, 1, y, 2, y)) {
        ++count;
    }

    if (x == y && line_is_sus(0, 0, 1, 1, 2, 2)) {
        ++count;
    }

    if (x + y == 2 && line_is_sus(0, 2, 1, 1, 2, 0)) {
        ++count;
    }

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = normalize_symbol(move.get_symbol());

    if (!in_bounds(x, y)) {
        return false;
    }

    if (sym != 'S' && sym != 'U') {
        return false;
    }

    if (board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    scores[player_index(sym)] += count_sus_through(x, y);

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < rows * columns) {
        return false;
    }

    int me = player_index(player.get_symbol());
    if (me == -1) {
        return false;
    }

    return scores[me] > scores[1 - me];
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < rows * columns) {
        return false;
    }

    int me = player_index(player.get_symbol());
    if (me == -1) {
        return false;
    }

    return scores[me] < scores[1 - me];
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < rows * columns) {
        return false;
    }

    int me = player_index(player.get_symbol());
    if (me == -1) {
        return false;
    }

    return scores[me] == scores[1 - me];
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    int me = player_index(board[x][y]);
    scores[me] -= count_sus_through(x, y);

    board[x][y] = BLANK;

    if (n_moves > 0) {
        --n_moves;
    }

    return true;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    char sym = normalize_symbol(symbol);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, sym);
            }
        }
    }

    return moves;
}

int SUSBoard::get_score(char symbol) const {
    int idx = player_index(symbol);
    if (idx == -1) {
        return 0;
    }
    return scores[idx];
}
