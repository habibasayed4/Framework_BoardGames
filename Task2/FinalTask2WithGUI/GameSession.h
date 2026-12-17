#pragma once
// Type-erased adapter between the Qt GUI and the existing bgf::GameEngine<T>
// (GameEngine<int> for Numerical Tic Tac Toe, GameEngine<char> for the rest).
// The existing Board / Player / GameEngine classes are used as they are.

#include <QString>
#include <array>
#include <memory>
#include <vector>

enum class GameId {
    Numerical = 1,
    Memory,
    FiveByFive,
    Word,
    Infinity,
    Misere,
    Diamond,
    FourInARow,
    Pyramid,
    SUS
};

enum class BoardStyle { Grid, Diamond, Connect4 };

// What the human has to provide besides a click on the board
enum class InputKind {
    Cell,    // click a cell, the symbol is the player's own
    Column,  // click a column (Four in a Row)
    Number,  // choose a number, then click a cell
    Letter   // choose a letter, then click a cell
};

struct GameInfo {
    GameId      id;
    QString     title;
    QString     tagline;     // one line for the launcher card
    QString     rules;       // shown inside the game window
    BoardStyle  style;
    InputKind   input;
    QString     badge[2];    // what to show next to each player ("X", "O", "odd" ...)
};

const GameInfo& gameInfo(GameId id);
const std::array<GameId, 10>& allGames();

struct PlayerConfig {
    QString name;
    bool    computer = false;   // false = human, true = random computer
};

class IGameSession {
public:
    virtual ~IGameSession() = default;

    virtual int rows() const = 0;
    virtual int cols() const = 0;

    // Text of every cell, "" for an empty one, "#" for a blocked (pyramid) cell.
    // While the game is running this is the board's *display* matrix
    // (so Memory Tic Tac Toe stays hidden); when it is over the real board is shown.
    virtual std::vector<std::vector<QString>> cells() const = 0;

    virtual bool    in_progress() const = 0;
    virtual QString status_message() const = 0;
    virtual int     winner() const = 0;            // 0 / 1, or -1 (no winner / draw / running)

    virtual int     current_player() const = 0;    // 0 or 1
    virtual bool    current_is_human() const = 0;
    virtual QString player_name(int idx) const = 0;
    virtual bool    player_is_computer(int idx) const = 0;

    // Human move. `value` is the chosen number / letter for InputKind::Number / Letter,
    // ignored otherwise. Returns false when the board rejects the move.
    virtual bool play(int row, int col, int value) = 0;

    // Lets a computer player move. Returns false if it could not.
    virtual bool step_ai() = 0;

    // Numerical Tic Tac Toe: numbers the current player may still use.
    virtual std::vector<int> available_numbers() const = 0;

    // Five by Five / SUS score of a player, -1 for games without scores.
    virtual int score(int idx) const = 0;
};

std::unique_ptr<IGameSession> makeSession(GameId id, const std::array<PlayerConfig, 2>& players);
