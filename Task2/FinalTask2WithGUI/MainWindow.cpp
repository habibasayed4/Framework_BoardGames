#include "MainWindow.h"
#include "GameWindow.h"
#include "PlayerSetupDialog.h"
#include "Theme.h"

#include <QFile>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent) : QWidget(parent) {
    setWindowTitle("Board Games");
    resize(820, 720);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(34, 28, 34, 26);
    root->setSpacing(6);

    auto* title = new QLabel("Board Games");
    title->setStyleSheet("font-size: 34px; font-weight: 800;");
    root->addWidget(title);

    auto* sub = new QLabel("Choose a game");
    sub->setStyleSheet(QString("font-size: 15px; color: %1;").arg(Theme::css(Theme::muted)));
    root->addWidget(sub);
    root->addSpacing(14);

    auto* grid = new QGridLayout;
    grid->setSpacing(14);
    int idx = 0;
    for (GameId id : allGames()) {
        const GameInfo& g = gameInfo(id);

        auto* card = new QPushButton;
        card->setObjectName("card");
        card->setCursor(Qt::PointingHandCursor);
        card->setMinimumHeight(86);
        card->setToolTip(g.rules);

        auto* lay = new QHBoxLayout(card);
        lay->setContentsMargins(16, 12, 16, 12);
        lay->setSpacing(14);

        auto* num = new QLabel(QString::number(static_cast<int>(id)));
        num->setAlignment(Qt::AlignCenter);
        num->setFixedSize(40, 40);
        num->setStyleSheet(QString("border-radius: 20px; font-weight: 800; font-size: 16px; "
                                   "background: %1; color: #0b1020;")
                               .arg(Theme::css(idx % 2 == 0 ? Theme::player1 : Theme::player2)));
        lay->addWidget(num);

        auto* texts = new QVBoxLayout;
        texts->setSpacing(2);
        auto* name = new QLabel(g.title);
        name->setStyleSheet("font-size: 16px; font-weight: 700; background: transparent;");
        auto* tag = new QLabel(g.tagline);
        tag->setStyleSheet(QString("font-size: 12px; color: %1; background: transparent;")
                               .arg(Theme::css(Theme::muted)));
        tag->setWordWrap(true);
        texts->addStretch(1);
        texts->addWidget(name);
        texts->addWidget(tag);
        texts->addStretch(1);
        lay->addLayout(texts, 1);

        // the labels must not swallow the clicks of the card button
        for (auto* w : card->findChildren<QLabel*>()) w->setAttribute(Qt::WA_TransparentForMouseEvents);

        connect(card, &QPushButton::clicked, this, [this, id] { launch(id); });
        grid->addWidget(card, idx / 2, idx % 2);
        ++idx;
    }
    root->addLayout(grid, 1);

    auto* exit = new QPushButton("Exit");
    exit->setFixedWidth(120);
    connect(exit, &QPushButton::clicked, this, &QWidget::close);
    root->addSpacing(10);
    root->addWidget(exit, 0, Qt::AlignRight);
}

void MainWindow::launch(GameId id) {
    const GameInfo& info = gameInfo(id);

    PlayerSetupDialog dlg(info, this);
    if (dlg.exec() != QDialog::Accepted) return;

    if (id == GameId::Word && !QFile::exists("dic.txt")) {
        QMessageBox::warning(this, "dic.txt not found",
                             "WordBoard reads its dictionary from \"dic.txt\" in the working directory, "
                             "and the file was not found there.\n\n"
                             "Without it no word is ever valid, so the game can only end in a draw. "
                             "Put dic.txt next to the executable (the folder the program is started from).");
    }

    auto* game = new GameWindow(id, dlg.players());
    game->setAttribute(Qt::WA_DeleteOnClose);
    connect(game, &QObject::destroyed, this, [this] { show(); });
    hide();
    game->show();
}
