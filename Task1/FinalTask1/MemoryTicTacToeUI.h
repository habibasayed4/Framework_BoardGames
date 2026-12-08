#pragma once 
#include "BoardGame_Framework.h"

using namespace std;
class MemoryTicTacToeUI : public bgf::ConsoleUI<char> {
public:
    MemoryTicTacToeUI();
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;

};
