#include "WordConsoleUI.h"
#include <limits>
WordConsoleUI:: WordConsoleUI() :bgf::ConsoleUI<char>(3) {

}
std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI:: setup_players() {
   std:: array<std::shared_ptr<bgf::Player<char>>, 2>players;
    const char* labels[2] = {"player1", "player2"};
    for (int i = 0; i < 2; i++) {
        bgf::PlayerType type = prompt_player_type(labels[i]);
        std::string name = prompt_player_name(labels[i]);
        if (type == bgf::PlayerType::RANDOM) {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name,'A');
        }
        else {
            players[i]=make_shared<bgf::Player<char>>(name,'A',bgf::PlayerType::HUMAN);
        }
    }
    return players;

}
std::optional<bgf::Move<char>> WordConsoleUI:: get_human_move(const bgf::Player<char>& player) {
    int a,b;
    char c;
    std::cout<<player.get_name()<<std::endl;
    std::cout<<"\nEnter row and column number: ";
    if (!(std::cin>>a>>b>>c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std:: nullopt;
    }

    return bgf::Move<char>(a,b,c);
}