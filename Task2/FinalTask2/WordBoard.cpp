#include "WordBoard.h"
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cctype>

void WordBoard:: load_dictionary(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Unable to open file " << filename << std::endl;
        return;
    }
    std::string line;
    while (file>>line) {
        std::transform(line.begin(), line.end(), line.begin(), ::toupper);
        if (line.size()==3) {
            dictionary.insert(line);
        }
    }
    dictionary_loaded = true;
}
bool WordBoard:: is_valid_word(const std::string& word) const {
    return dictionary.count(word)>0;
}
bool WordBoard:: check_lines() const {
    for (int i=0;i<3;i++) {
        std::string row = {board[i][0],board[i][1],board[i][2]};
       std:: string col = {board[0][i],board[1][i],board[2][i]};
        if (is_valid_word(row) or is_valid_word(col)) {
            return true;
        }
    }
        std::string d1 = {board[0][0],board[1][1],board[2][2]};
        std:: string d2 = {board[0][2],board[1][1],board[2][0]};
        if (is_valid_word(d1) or is_valid_word(d2)) {
            return true;
        }
    return false;
}

WordBoard:: WordBoard() :bgf::Board<char>(3,3,' ') {
    if (!dictionary_loaded) {
        load_dictionary("dic.txt");
    }
}
bool WordBoard:: update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(x,y) or board[x][y]!=' ' or !isalpha(symbol)) {
        return false;
    }
    board[x][y] = toupper(symbol);
    n_moves++;
    wordFormedOnLastMove = check_lines();
    return true;
}
bool WordBoard:: is_win(const bgf::Player<char>& player) const {
    return wordFormedOnLastMove;
}
bool WordBoard:: is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !wordFormedOnLastMove;
}
std::vector<bgf::Move<char>> WordBoard:: get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i=0; i<3; i++) {
        for (int j=0; j<3; j++) {
            if (board[i][j]==' ')
            for (int k=65; k<91; k++) {
                moves.push_back(bgf::Move<char>(i, j, (char)k));

            }
        }
    }
    return moves;
}
std::unique_ptr<bgf::Board<char>> WordBoard:: clone() const {
    return std::make_unique<WordBoard>(*this);
}