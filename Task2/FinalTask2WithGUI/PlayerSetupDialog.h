#pragma once
#include <QDialog>
#include <array>
#include "GameSession.h"

class QLineEdit;
class QComboBox;

// Asks for the two player names and whether each one is a human or the computer
// (replaces the console prompts of the old setup_players()).
class PlayerSetupDialog : public QDialog {
    Q_OBJECT
public:
    PlayerSetupDialog(const GameInfo& info, QWidget* parent = nullptr);
    std::array<PlayerConfig, 2> players() const;

private:
    std::array<QLineEdit*, 2> name_{};
    std::array<QComboBox*, 2> type_{};
};
