#include "DiamondTicTacToeBoard.h"
#include <cctype>

Diamondboard::Diamondboard() : bgf::Board<char>(5, 5, BLANK) {}

char Diamondboard::normalize_symbol(char c)
{
    return static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
}

bool Diamondboard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = normalize_symbol(move.get_symbol());
    if (!in_bounds(x, y) || board[x][y] != BLANK || (sym != 'X' && sym != 'O'))
    {
        return false;
    }
    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool Diamondboard::has_line_in_direction(char sym, int length, int dx, int dy) const
{
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            bool found = true;
            for (int k = 0; k < length; k++)
            {
                int x = i + k * dx;
                int y = j + k * dy;
                if (!in_bounds(x, y) || board[x][y] != sym)
                {
                    found = false;
                    break;
                }
            }
            if (found)
            {
                return true;
            }
        }
    }
    return false;
}

bool Diamondboard::is_win(const bgf::Player<char> &player) const
{
    char sym = normalize_symbol(player.get_symbol());
    int dx[4] = {1, 0, 1, 1};
    int dy[4] = {0, 1, 1, -1};
    bool three[4] = {false};
    bool four[4] = {false};
    for (int d = 0; d < 4; d++)
    {
        three[d] = has_line_in_direction(sym, 3, dx[d], dy[d]);
        four[d] = has_line_in_direction(sym, 4, dx[d], dy[d]);
    }

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {

            if (i != j && three[i] && four[j])
            {
                return true;
            }
        }
    }
    return false;
}

bool Diamondboard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 25 && !is_win(player);
}

std::vector<bgf::Move<char>> Diamondboard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    char sym = normalize_symbol(symbol);
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] == BLANK)
            {
                moves.push_back(bgf::Move<char>(i, j, sym));
            }
        }
    }
    return moves;
}
