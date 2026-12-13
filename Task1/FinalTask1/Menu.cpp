#include "Menu.h"
#include "Runner.h"
#include <iostream>
#include <limits>
using namespace std;

void Menu::display() {
    cout << "\n===== Board Games =====\n";
    cout << "1. Numerical Tic Tac Toe\n";
    cout << "2. Memory Tic Tac Toe\n";
    cout << "3. Five by Five by Five\n";
    cout << "4. Word Tic Tac Toe\n";
    cout << "0. Exit\n";
    cout << "Choose a game: ";
}

void Menu::run() {
    while (true) {
        display();

        int choice;
        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Try again.\n";
            continue;
        }

        if (choice == 1) {
            Runner::NumericalTicTacToeRunner();
        }
        else if (choice == 2) {
            Runner::MemoryTicTacToeRunner();
        }
        else if (choice == 3) {
            Runner::FiveByFiveRunner();
        }
        else if (choice == 4) {
            Runner::WordTicTacToeRunner();
        }
        else if (choice == 0) {
            cout << "Goodbye!\n";
            break;
        }
        else {
            cout << "Invalid choice. Try again.\n";
        }
    }
}