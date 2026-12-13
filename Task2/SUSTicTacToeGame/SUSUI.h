#pragma once
#include "BoardGame_Framework.h"

class SUSUI : public bgf::ConsoleUI<char> {
public:
    SUSUI();
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
};
