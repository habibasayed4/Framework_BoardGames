#pragma once
#include <QWidget>
#include "GameSession.h"

// Qt replacement for the console Menu: one card per game.
class MainWindow : public QWidget {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

public slots:
    void launch(GameId id);
};
