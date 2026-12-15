#include "FiveByFiveConsoleUI.h"


FiveByFiveConsoleUI:: FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI:: setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = {'X','O'};
    const char* labels[2] = { "Player 1 : X", "Player 2 : O" };
    for (int i = 0; i < 2; i++) {
        bgf::PlayerType type = prompt_player_type(labels[i]);
        std::string name = prompt_player_name(labels[i]);
        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}
std::optional<bgf::Move<char>> FiveByFiveConsoleUI:: get_human_move(const bgf::Player<char>& player) {
    int a,b;
    std::cout<< player.get_name()<<" "<<player.get_symbol();
    std::cout<<"\nEnter number of row and column: ";
    if (!(std::cin >>a>>b)) {
       std:: cin.clear();
       std:: cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(a, b,player.get_symbol());

}
