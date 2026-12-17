#include "BoardGame_Framework.h"
#include "InfinityTicTacToeBoard.h"
#include <cctype>

Infinityboard::Infinityboard()
    : bgf::Board<char>(3, 3, BLANK)
{
}

char Infinityboard::normalize_symbol(char c)
{
    return static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
}

bool Infinityboard::has_three_in_line(char sym) const
{
    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym)
        {
            return true;
        }

        if (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym)
        {
            return true;
        }
    }

    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym)
    {
        return true;
    }

    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym)
    {
        return true;
    }

    return false;
}

bool Infinityboard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = normalize_symbol(move.get_symbol());

    if (!in_bounds(x, y))
    {
        return false;
    }

    if (sym != 'X' && sym != 'O')
    {
        return false;
    }

    if (board[x][y] != BLANK)
    {
        return false;
    }

    int count = 0;
    for (size_t i = 0; i < movehistory.size(); ++i)
    {
        if (board[movehistory[i].first][movehistory[i].second] == sym)
        {
            ++count;
        }
    }

    if (count == 3)
    {
        for (size_t i = 0; i < movehistory.size(); ++i)
        {
            int r = movehistory[i].first;
            int c = movehistory[i].second;

            if (board[r][c] == sym)
            {
                board[r][c] = BLANK;
                movehistory.erase(movehistory.begin() + i);
                break;
            }
        }
    }

    board[x][y] = sym;
    movehistory.push_back({x, y});
    ++n_moves;

    return true;
}

bool Infinityboard::is_win(const bgf::Player<char> &player) const
{
    return has_three_in_line(normalize_symbol(player.get_symbol()));
}

bool Infinityboard::is_draw(const bgf::Player<char> &player) const
{
    return false;
}

std::vector<bgf::Move<char>> Infinityboard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    char sym = normalize_symbol(symbol);

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK)
            {
                moves.emplace_back(i, j, sym);
            }
        }
    }

    return moves;
}