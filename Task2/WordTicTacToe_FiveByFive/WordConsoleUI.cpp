#include "WordConsoleUI.h"
using namespace std;
#include <limits>
WordConsoleUI:: WordConsoleUI() :bgf::ConsoleUI<char>(3) {

}
array<shared_ptr<bgf::Player<char>>, 2> WordConsoleUI:: setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2>players;
    const char* labels[2] = {"player1", "player2"};
    for (int i = 0; i < 2; i++) {
        bgf::PlayerType type = prompt_player_type(labels[i]);
        string name = prompt_player_name(labels[i]);
        if (type == bgf::PlayerType::RANDOM) {
            players[i] = make_shared<bgf::RandomPlayer<char>>(name,'A');
        }
        else {
            players[i]=make_shared<bgf::Player<char>>(name,'A',bgf::PlayerType::HUMAN);
        }
    }
    return players;

}
optional<bgf::Move<char>> WordConsoleUI:: get_human_move(const bgf::Player<char>& player) {
    int a,b;
    char c;
    cout<<player.get_name()<<endl;
    cout<<"\nEnter row and column number: ";
    if (!(cin>>a>>b>>c)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return bgf::Move<char>(a,b,c);
}