#include "GameSession.h"

#include "BoardGame_Framework.h"
#include "NumericalTicTacToeBoard.h"
#include "MemoryTicTacToeBoard.h"
#include "FiveByFiveBoard.h"
#include "WordBoard.h"
#include "InfinityTicTacToeBoard.h"
#include "MisereTicTacToeBoard.h"
#include "DiamondTicTacToeBoard.h"
#include "FourInARowBoard.h"
#include "PyramidBoard.h"
#include "SUSBoard.h"

#include <type_traits>

// ---------------------------------------------------------------------------
// Game catalogue
// ---------------------------------------------------------------------------
static const std::array<GameInfo, 10>& catalogue() {
    static const std::array<GameInfo, 10> games = {{
        { GameId::Numerical, "Numerical Tic Tac Toe",
          "Make a line that adds up to 15",
          "Player 1 plays the odd numbers (1, 3, 5, 7, 9), Player 2 the even numbers (2, 4, 6, 8). "
          "Every number can be used once. Pick a number, then click an empty cell. "
          "The first line (row, column or diagonal) of three numbers that sums to 15 wins.",
          BoardStyle::Grid, InputKind::Number, { "odd", "even" } },

        { GameId::Memory, "Memory Tic Tac Toe",
          "Tic Tac Toe where the marks are hidden",
          "Classic 3x3 Tic Tac Toe, but the marks are never shown during the game. "
          "Remember where everybody played - clicking a cell that is already taken is rejected "
          "and you have to try again. Three in a row wins. The board is revealed at the end.",
          BoardStyle::Grid, InputKind::Cell, { "X", "O" } },

        { GameId::FiveByFive, "Five by Five",
          "Score points for every three in a row",
          "24 moves are played on a 5x5 board. Every three-in-a-row (horizontal, vertical or diagonal) "
          "scores a point for its owner, overlapping lines count separately. "
          "After the 24th move the player with more points wins.",
          BoardStyle::Grid, InputKind::Cell, { "X", "O" } },

        { GameId::Word, "Word Tic Tac Toe",
          "Form a three-letter word",
          "Pick a letter, then click an empty cell. Whoever forms a valid three-letter word "
          "in a row, column or diagonal wins. Both players can use any letter. "
          "Words are checked against dic.txt.",
          BoardStyle::Grid, InputKind::Letter, { "letters", "letters" } },

        { GameId::Infinity, "Infinity Tic Tac Toe",
          "Only your three newest marks stay",
          "Each player can have at most three marks on the board: placing a fourth one "
          "removes your oldest mark. Three in a row wins. There are no draws.",
          BoardStyle::Grid, InputKind::Cell, { "X", "O" } },

        { GameId::Misere, "Misere Tic Tac Toe",
          "Whoever makes three in a row loses",
          "Tic Tac Toe reversed: if you complete a line of three of your own marks, you lose. "
          "If the board fills up without that, it is a draw.",
          BoardStyle::Grid, InputKind::Cell, { "X", "O" } },

        { GameId::Diamond, "Diamond Tic Tac Toe",
          "A line of 3 and a line of 4 together",
          "Play on the diamond shaped 5x5 board. To win you need a line of three marks in one direction "
          "and a line of four marks in a different direction. The board filling up is a draw.",
          BoardStyle::Diamond, InputKind::Cell, { "X", "O" } },

        { GameId::FourInARow, "Four in a Row",
          "Drop discs and connect four",
          "Click a column to drop your disc to the lowest free spot. "
          "Connect four discs horizontally, vertically or diagonally to win.",
          BoardStyle::Connect4, InputKind::Column, { "X", "O" } },

        { GameId::Pyramid, "Pyramid",
          "Tic Tac Toe on a pyramid",
          "Nine cells arranged as a pyramid. Complete three in a row across a row, "
          "down the middle column or along one of the two slanted sides to win.",
          BoardStyle::Grid, InputKind::Cell, { "X", "O" } },

        { GameId::SUS, "SUS",
          "Spell S-U-S as often as you can",
          "Player 1 always places an S, Player 2 always places a U. Every S-U-S line you complete "
          "with your move scores a point. When the board is full, the higher score wins.",
          BoardStyle::Grid, InputKind::Cell, { "S", "U" } },
    }};
    return games;
}

const GameInfo& gameInfo(GameId id) {
    return catalogue()[static_cast<size_t>(id) - 1];
}

const std::array<GameId, 10>& allGames() {
    static const std::array<GameId, 10> ids = {
        GameId::Numerical, GameId::Memory, GameId::FiveByFive, GameId::Word, GameId::Infinity,
        GameId::Misere, GameId::Diamond, GameId::FourInARow, GameId::Pyramid, GameId::SUS
    };
    return ids;
}

// ---------------------------------------------------------------------------
// Session<T> : wraps bgf::GameEngine<T>
// ---------------------------------------------------------------------------
namespace {

QString cellText(int v)  { return v == 0 ? QString() : QString::number(v); }
QString cellText(char c) { return c == ' ' ? QString() : QString(QChar(c)); }

template <typename T>
class Session final : public IGameSession {
    GameId id_;
    InputKind input_;
    std::shared_ptr<bgf::Board<T>> board_;
    std::array<std::shared_ptr<bgf::Player<T>>, 2> players_;
    std::array<bool, 2> computer_;
    bgf::GameEngine<T> engine_;

public:
    Session(GameId id,
            std::shared_ptr<bgf::Board<T>> board,
            std::array<std::shared_ptr<bgf::Player<T>>, 2> players,
            std::array<bool, 2> computer)
        : id_(id),
          input_(gameInfo(id).input),
          board_(board),
          players_(players),
          computer_(computer),
          engine_(board, players, nullptr) {}

    int rows() const override { return board_->get_rows(); }
    int cols() const override { return board_->get_columns(); }

    std::vector<std::vector<QString>> cells() const override {
        const std::vector<std::vector<T>> m = in_progress() ? board_->get_display_matrix()
                                                            : board_->get_board_matrix();
        std::vector<std::vector<QString>> out;
        out.reserve(m.size());
        for (const auto& row : m) {
            std::vector<QString> r;
            r.reserve(row.size());
            for (T v : row) r.push_back(cellText(v));
            out.push_back(std::move(r));
        }
        return out;
    }

    bool in_progress() const override { return engine_.get_status() == bgf::GameStatus::IN_PROGRESS; }

    QString status_message() const override {
        return QString::fromStdString(engine_.get_status_message());
    }

    int winner() const override {
        switch (engine_.get_status()) {
            case bgf::GameStatus::WIN:  return current_player();
            case bgf::GameStatus::LOSE: return 1 - current_player();
            default:                    return -1;
        }
    }

    int current_player() const override {
        return &engine_.get_current_player() == players_[0].get() ? 0 : 1;
    }

    bool current_is_human() const override {
        return engine_.get_current_player().get_type() == bgf::PlayerType::HUMAN;
    }

    QString player_name(int idx) const override {
        return QString::fromStdString(players_[idx]->get_name());
    }

    bool player_is_computer(int idx) const override { return computer_[idx]; }

    bool play(int row, int col, int value) override {
        T symbol = players_[current_player()]->get_symbol();
        if (input_ == InputKind::Number || input_ == InputKind::Letter)
            symbol = static_cast<T>(value);
        return engine_.submit_move(bgf::Move<T>(row, col, symbol));
    }

    bool step_ai() override { return engine_.step_ai(); }

    std::vector<int> available_numbers() const override {
        std::vector<int> out;
        if constexpr (std::is_same_v<T, int>) {
            bool used[10] = {};
            for (const auto& row : board_->get_board_matrix())
                for (int v : row)
                    if (v > 0 && v < 10) used[v] = true;
            const int parity = engine_.get_current_player().get_symbol() % 2;
            for (int k = 1; k < 10; ++k)
                if (!used[k] && k % 2 == parity) out.push_back(k);
        }
        return out;
    }

    int score(int idx) const override {
        if constexpr (std::is_same_v<T, char>) {
            if (id_ == GameId::FiveByFive) {
                if (auto* b = dynamic_cast<const FiveByFiveBoard*>(board_.get()))
                    return b->get_score(idx == 0 ? 'X' : 'O');
            } else if (id_ == GameId::SUS) {
                if (auto* b = dynamic_cast<const SUSBoard*>(board_.get()))
                    return b->get_score(idx == 0 ? 'S' : 'U');
            }
        }
        return -1;
    }
};

template <typename T>
std::array<std::shared_ptr<bgf::Player<T>>, 2>
makePlayers(const std::array<PlayerConfig, 2>& cfg, T s0, T s1) {
    const T symbols[2] = { s0, s1 };
    std::array<std::shared_ptr<bgf::Player<T>>, 2> players;
    for (int i = 0; i < 2; ++i) {
        QString n = cfg[i].name.trimmed();
        if (n.isEmpty()) n = QString("Player %1").arg(i + 1);
        const std::string name = n.toStdString();
        if (cfg[i].computer)
            players[i] = std::make_shared<bgf::RandomPlayer<T>>(name, symbols[i]);
        else
            players[i] = std::make_shared<bgf::Player<T>>(name, symbols[i], bgf::PlayerType::HUMAN);
    }
    return players;
}

template <typename T, typename BoardT>
std::unique_ptr<IGameSession> build(GameId id, const std::array<PlayerConfig, 2>& cfg, T s0, T s1) {
    auto players = makePlayers<T>(cfg, s0, s1);
    auto board   = std::make_shared<BoardT>();
    return std::make_unique<Session<T>>(id, board, players,
                                        std::array<bool, 2>{ cfg[0].computer, cfg[1].computer });
}

} // namespace

std::unique_ptr<IGameSession> makeSession(GameId id, const std::array<PlayerConfig, 2>& cfg) {
    switch (id) {
        case GameId::Numerical:  return build<int,  NumericalTicTacToeBoard>(id, cfg, 1, 2);
        case GameId::Memory:     return build<char, MemoryTicTacToeBoard>(id, cfg, 'X', 'O');
        case GameId::FiveByFive: return build<char, FiveByFiveBoard>(id, cfg, 'X', 'O');
        case GameId::Word:       return build<char, WordBoard>(id, cfg, 'A', 'A');
        case GameId::Infinity:   return build<char, Infinityboard>(id, cfg, 'X', 'O');
        case GameId::Misere:     return build<char, Misereboard>(id, cfg, 'X', 'O');
        case GameId::Diamond:    return build<char, Diamondboard>(id, cfg, 'X', 'O');
        case GameId::FourInARow: return build<char, FourInARowBoard>(id, cfg, 'X', 'O');
        case GameId::Pyramid:    return build<char, PyramidBoard>(id, cfg, 'X', 'O');
        case GameId::SUS:        return build<char, SUSBoard>(id, cfg, 'S', 'U');
    }
    return nullptr;
}
