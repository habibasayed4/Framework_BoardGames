#pragma once
#include "BoardGame_Framework.h"
using namespace std;
class InfinityUI : public bgf::ConsoleUI<char>
{
public:
    InfinityUI();
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char> &player) override;
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};