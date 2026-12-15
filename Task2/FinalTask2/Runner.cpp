#include "Runner.h"
#include "NumericalTicTacToeBoard.h"
#include "NumericalTicTacToeUI.h"
#include "MemoryTicTacToeBoard.h"
#include "MemoryTicTacToeUI.h"
#include "FiveByFiveBoard.h"
#include "FiveByFiveConsoleUI.h"
#include "WordConsoleUI.h"
#include "WordBoard.h"
#include "InfinityTicTacToeBoard.h" 
#include "InfinityTicTacToeUI.h"
#include "MisereTicTacToeBoard.h"
#include "MisereTicTacToeUI.h"
#include "DiamondTicTacToeBoard.h"
#include "DiamondTicTacToeUI.h"
#include "FourInARowBoard.h"
#include "FourInARowUI.h"  
#include "PyramidBoard.h"
#include "PyramidUI.h"
#include "SUSBoard.h"
#include "SUSUI.h"

void Runner::NumericalTicTacToeRunner() {
    auto ui      = std::make_shared<NumericalTicTacToeUI>();
    auto board   = std::make_shared<NumericalTicTacToeBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();
}

void Runner::MemoryTicTacToeRunner() {
    auto board   = std::make_shared<MemoryTicTacToeBoard>();
    auto ui      = std::make_shared<MemoryTicTacToeUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Runner :: FiveByFiveRunner() {
    auto board   = std::make_shared<FiveByFiveBoard>();
    auto ui      = std::make_shared<FiveByFiveConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Runner::WordTicTacToeRunner() {
    auto board   = std::make_shared<WordBoard>();
    auto ui      = std::make_shared<WordConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void Runner::InfinityTicTacToeRunner() {
    auto board   = std::make_shared<Infinityboard>();
    auto ui      = std::make_shared<InfinityUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Runner::MisereTicTacToeRunner() {
    auto board   = std::make_shared<Misereboard>();
    auto ui      = std::make_shared<MisereUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Runner::DiamondTicTacToeRunner() {
    auto board   = std::make_shared<Diamondboard>();
    auto ui      = std::make_shared<DiamondUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Runner::FourInARowRunner() {
    auto board   = std::make_shared<FourInARowBoard>();
    auto ui      = std::make_shared<FourInARowUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Runner::PyramidRunner() {
    auto board   = std::make_shared<PyramidBoard>();
    auto ui      = std::make_shared<PyramidUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}
void Runner::SUSRunner() {
    auto board   = std::make_shared<SUSBoard>();
    auto ui      = std::make_shared<SUSUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}