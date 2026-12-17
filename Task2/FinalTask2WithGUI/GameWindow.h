#pragma once
#include <QWidget>
#include <QTimer>
#include <array>
#include <memory>
#include <vector>
#include "GameSession.h"

class BoardView;
class QLabel;
class QPushButton;
class QButtonGroup;

// The window of one running game: players, board, number/letter picker, status.
class GameWindow : public QWidget {
    Q_OBJECT
public:
    GameWindow(GameId id, std::array<PlayerConfig, 2> players, QWidget* parent = nullptr);

private slots:
    void onCellClicked(int row, int col);
    void aiMove();
    void newGame();

private:
    void refresh();
    void updatePlayerCards();
    void updatePicker();
    void clearPick();
    void showNotice(const QString& text);
    void showGameOver();

    GameInfo info_;
    std::array<PlayerConfig, 2> config_;
    std::unique_ptr<IGameSession> session_;

    BoardView* board_ = nullptr;
    std::array<QLabel*, 2> card_{};
    QLabel* turn_ = nullptr;
    QLabel* notice_ = nullptr;

    QWidget* picker_ = nullptr;
    std::vector<QPushButton*> pickButtons_;   // index = value (numbers) or letter - 'A'
    QButtonGroup* pickGroup_ = nullptr;
    int pickValue_ = -1;

    QTimer aiTimer_;
};
