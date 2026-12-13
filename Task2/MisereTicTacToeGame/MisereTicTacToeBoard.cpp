#include "MisereTicTacToeBoard.h"
#include <cctype>

Misereboard::Misereboard()
    : bgf::Board<char>(3, 3, BLANK)
{
}
bool Misereboard::has_three_in_line(char sym) const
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
char Misereboard::normalize_symbol(char c)
{
    return static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
}

bool Misereboard::update_board(const bgf::Move<char> &move)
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

    board[x][y] = sym;
    ++n_moves;

    return true;
}
bool Misereboard::is_lose(const bgf::Player<char> &player) const
{
    char sym = normalize_symbol(player.get_symbol());

    return has_three_in_line(sym);
}
bool Misereboard::is_draw(const bgf::Player<char> &) const
{
    return n_moves == 9;
}
bool Misereboard::is_win(const bgf::Player<char> &) const
{
    return false;
}
bool Misereboard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
    {
        return false;
    }
    board[x][y] = BLANK;
    n_moves--;
    return true;
}
std::unique_ptr<bgf::Board<char>> Misereboard::clone() const
{
    return std::make_unique<Misereboard>(*this);
}
std::vector<bgf::Move<char>> Misereboard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    char sym = normalize_symbol(symbol);
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == BLANK)
            {
                moves.push_back(bgf::Move<char>(i, j, sym));
            }
        }
    }
    return moves;
}
