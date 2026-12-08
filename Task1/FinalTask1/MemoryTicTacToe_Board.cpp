#include "MemoryTicTacToe_Board.h"
#include <cctype>
#include <memory>
#include <vector>

MemoryTicTacToe::MemoryTicTacToe()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool MemoryTicTacToe::has_three_in_line(char sym) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == sym &&
            board[i][1] == sym &&
            board[i][2] == sym) {
            return true;
        }

        if (board[0][i] == sym &&
            board[1][i] == sym &&
            board[2][i] == sym) {
            return true;
        }
    }

    if (board[0][0] == sym &&
        board[1][1] == sym &&
        board[2][2] == sym) {
        return true;
    }

    if (board[0][2] == sym &&
        board[1][1] == sym &&
        board[2][0] == sym) {
        return true;
    }

    return false;
}

char MemoryTicTacToe::normalize_symbol(char c) {
    return static_cast<char>(
        std::toupper(static_cast<unsigned char>(c))
    );
}

bool MemoryTicTacToe::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = normalize_symbol(move.get_symbol());

    if (!in_bounds(x, y)) {
        return false;
    }

    if (sym != 'X' && sym != 'O') {
        return false;
    }

    if (board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    return true;
}

std::vector<std::vector<char>>
MemoryTicTacToe::get_display_matrix() const {

    return std::vector<std::vector<char>>(
        rows, std::vector<char>(columns, BLANK)
    );
}

bool MemoryTicTacToe::is_win(
    const bgf::Player<char>& player
) const {
    return has_three_in_line(
        normalize_symbol(player.get_symbol())
    );
}

bool MemoryTicTacToe::is_lose(
    const bgf::Player<char>& player
) const {

    char sym = normalize_symbol(player.get_symbol());

    char opp = (sym == 'X') ? 'O' : 'X';

    return has_three_in_line(opp);
}

bool MemoryTicTacToe::is_draw(
    const bgf::Player<char>& player
) const {

    return !is_win(player) &&
           !is_lose(player) &&
           n_moves >= 9;
}

bool MemoryTicTacToe::undo_move(
    const bgf::Move<char>& move
) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;

    if (n_moves > 0) {
        --n_moves;
    }

    return true;
}
std::unique_ptr<bgf::Board<char>>
MemoryTicTacToe::clone() const {
    return std::make_unique<MemoryTicTacToe>(*this);
}
std::vector<bgf::Move<char>>
MemoryTicTacToe::get_valid_moves(char symbol) const {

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