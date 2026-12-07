#pragma once
#include "BoardGame_Framework.h"
using namespace std;
class MemoryTicTacToeAI : public bgf::Player<char> {
public:
    MemoryTicTacToeAI(string name, char symbol);

    optional<bgf::Move<char>> choose_move() override; 
};