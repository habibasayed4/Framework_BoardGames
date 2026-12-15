#include "Menu.h"
#include "Runner.h"
#include <iostream>
#include <limits>


void Menu::display() {
    std::cout << "\n===== Board Games =====\n";
    std::cout << "1. Numerical Tic Tac Toe\n";
    std::cout << "2. Memory Tic Tac Toe\n";
    std::cout << "3. Five by Five by Five\n";
    std::cout << "4. Word Tic Tac Toe\n";
    std::cout << "5. Infinity Tic Tac Toe\n";
    std::cout << "6. Misere Tic Tac Toe\n";
    std::cout << "7. Diamond Tic Tac Toe\n";
    std::cout << "8. Four in a Row\n";
    std::cout << "9. Pyramid\n";
    std::cout << "10. SUS\n";
    std::cout << "0. Exit\n";
    std::cout << "Choose a game: ";
}

void Menu::run() {
    while (true) {
        display();

        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Try again.\n";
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
        else if (choice == 5) {
            Runner::InfinityTicTacToeRunner();
        }
        else if (choice == 6) {
            Runner::MisereTicTacToeRunner();
        }
        else if (choice == 7) {
            Runner::DiamondTicTacToeRunner();
        }
        else if (choice == 8) {
            Runner::FourInARowRunner();
        }
        else if (choice == 9) {
            Runner::PyramidRunner();
        }
        else if (choice == 10) {
            Runner::SUSRunner();
        }
        else if (choice == 0) {
            std::cout << "Goodbye!\n";
            break;
        }
        else {
            std::cout << "Invalid choice. Try again.\n";
        }
    }
}