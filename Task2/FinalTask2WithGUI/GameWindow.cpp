#include "GameWindow.h"
#include "BoardView.h"
#include "Theme.h"

#include <algorithm>

#include <QButtonGroup>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

GameWindow::GameWindow(GameId id, std::array<PlayerConfig, 2> players, QWidget* parent)
    : QWidget(parent), info_(gameInfo(id)), config_(players) {
    setWindowTitle(info_.title);
    resize(720, 860);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(22, 18, 22, 18);
    root->setSpacing(12);

    auto* title = new QLabel(info_.title);
    title->setStyleSheet("font-size: 24px; font-weight: 700;");
    root->addWidget(title);

    auto* rules = new QLabel(info_.rules);
    rules->setWordWrap(true);
    rules->setStyleSheet(QString("color: %1; font-size: 13px;").arg(Theme::css(Theme::muted)));
    root->addWidget(rules);

    // player cards
    auto* cards = new QHBoxLayout;
    cards->setSpacing(12);
    for (int i = 0; i < 2; ++i) {
        card_[i] = new QLabel;
        card_[i]->setAlignment(Qt::AlignCenter);
        card_[i]->setMinimumHeight(58);
        cards->addWidget(card_[i], 1);
    }
    root->addLayout(cards);

    // board
    board_ = new BoardView(info_.style);
    root->addWidget(board_, 1);
    connect(board_, &BoardView::cellClicked, this, &GameWindow::onCellClicked);

    // number / letter picker
    picker_ = new QWidget;
    pickGroup_ = new QButtonGroup(this);
    pickGroup_->setExclusive(true);
    auto* grid = new QGridLayout(picker_);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setSpacing(6);
    if (info_.input == InputKind::Number) {
        pickButtons_.assign(10, nullptr);
        for (int n = 1; n <= 9; ++n) {
            auto* b = new QPushButton(QString::number(n));
            b->setObjectName("pick");
            b->setCheckable(true);
            pickGroup_->addButton(b);
            pickButtons_[n] = b;
            grid->addWidget(b, 0, n - 1);
            connect(b, &QPushButton::clicked, this, [this, n] { pickValue_ = n; });
        }
    } else if (info_.input == InputKind::Letter) {
        pickButtons_.assign(26, nullptr);
        for (int k = 0; k < 26; ++k) {
            auto* b = new QPushButton(QString(QChar('A' + k)));
            b->setObjectName("pick");
            b->setCheckable(true);
            pickGroup_->addButton(b);
            pickButtons_[k] = b;
            grid->addWidget(b, k / 13, k % 13);
            connect(b, &QPushButton::clicked, this, [this, k] { pickValue_ = 'A' + k; });
        }
    }
    picker_->setVisible(info_.input == InputKind::Number || info_.input == InputKind::Letter);
    root->addWidget(picker_);

    turn_ = new QLabel;
    turn_->setAlignment(Qt::AlignCenter);
    turn_->setStyleSheet("font-size: 18px; font-weight: 700;");
    root->addWidget(turn_);

    notice_ = new QLabel;
    notice_->setAlignment(Qt::AlignCenter);
    notice_->setMinimumHeight(20);
    notice_->setStyleSheet(QString("color: %1; font-weight: 600;").arg(Theme::css(Theme::danger)));
    root->addWidget(notice_);

    auto* buttons = new QHBoxLayout;
    auto* again = new QPushButton("New game");
    auto* back = new QPushButton("Back to menu");
    buttons->addStretch(1);
    buttons->addWidget(again);
    buttons->addWidget(back);
    buttons->addStretch(1);
    root->addLayout(buttons);
    connect(again, &QPushButton::clicked, this, &GameWindow::newGame);
    connect(back, &QPushButton::clicked, this, &QWidget::close);

    aiTimer_.setSingleShot(true);
    aiTimer_.setInterval(600);
    connect(&aiTimer_, &QTimer::timeout, this, &GameWindow::aiMove);

    newGame();
}

void GameWindow::newGame() {
    aiTimer_.stop();
    session_ = makeSession(info_.id, config_);
    clearPick();
    notice_->clear();
    refresh();
}

void GameWindow::clearPick() {
    pickValue_ = -1;
    if (!pickGroup_) return;
    pickGroup_->setExclusive(false);
    for (auto* b : pickGroup_->buttons()) b->setChecked(false);
    pickGroup_->setExclusive(true);
}

void GameWindow::showNotice(const QString& text) {
    notice_->setText(text);
}

void GameWindow::updatePlayerCards() {
    const int cur = session_->in_progress() ? session_->current_player() : -1;
    const int win = session_->winner();
    for (int i = 0; i < 2; ++i) {
        const QColor accent = i == 0 ? Theme::player1 : Theme::player2;
        QString line1 = session_->player_name(i).toHtmlEscaped();
        if (session_->player_is_computer(i)) line1 += " <span style='color:" + Theme::css(Theme::muted) + "'>(computer)</span>";
        QString line2 = info_.badge[i];
        const int sc = session_->score(i);
        if (sc >= 0) line2 += QString("  -  score %1").arg(sc);
        if (win == i) line2 += "  -  winner";

        card_[i]->setText(QString("<div style='font-size:15px; font-weight:700'>%1</div>"
                                  "<div style='color:%2; font-size:12px'>%3</div>")
                              .arg(line1, Theme::css(accent), line2.toHtmlEscaped()));
        const bool active = (cur == i) || (win == i);
        card_[i]->setStyleSheet(QString("border-radius: 12px; border: 2px solid %1; background: %2;")
                                    .arg(active ? Theme::css(accent) : Theme::css(Theme::border),
                                         Theme::css(active ? Theme::surface2 : Theme::surface)));
    }
}

void GameWindow::updatePicker() {
    if (!picker_->isVisible() && !(info_.input == InputKind::Number || info_.input == InputKind::Letter))
        return;
    const bool human = session_->in_progress() && session_->current_is_human();
    if (info_.input == InputKind::Number) {
        const auto avail = session_->available_numbers();
        for (int n = 1; n <= 9; ++n) {
            const bool ok = human && std::find(avail.begin(), avail.end(), n) != avail.end();
            pickButtons_[n]->setEnabled(ok);
            if (!ok && pickButtons_[n]->isChecked()) clearPick();
        }
    } else {
        for (auto* b : pickButtons_) b->setEnabled(human);
    }
}

void GameWindow::refresh() {
    board_->setCells(session_->cells());
    updatePlayerCards();
    updatePicker();

    if (session_->in_progress()) {
        const int cur = session_->current_player();
        const QString name = session_->player_name(cur);
        if (session_->current_is_human()) {
            QString hint;
            if (info_.input == InputKind::Number) hint = " - pick a number, then a cell";
            else if (info_.input == InputKind::Letter) hint = " - pick a letter, then a cell";
            else if (info_.input == InputKind::Column) hint = " - click a column";
            turn_->setText(QString("%1's turn%2").arg(name, hint));
            board_->setInteractive(true);
        } else {
            turn_->setText(QString("%1 (computer) is thinking...").arg(name));
            board_->setInteractive(false);
            aiTimer_.start();
        }
        turn_->setStyleSheet(QString("font-size: 18px; font-weight: 700; color: %1;")
                                 .arg(Theme::css(cur == 0 ? Theme::player1 : Theme::player2)));
    } else {
        board_->setInteractive(false);
        turn_->setText(session_->status_message());
        turn_->setStyleSheet(QString("font-size: 20px; font-weight: 800; color: %1;")
                                 .arg(Theme::css(Theme::good)));
        QTimer::singleShot(350, this, &GameWindow::showGameOver);
    }
}

void GameWindow::onCellClicked(int row, int col) {
    if (!session_->in_progress() || !session_->current_is_human()) return;

    if (info_.input == InputKind::Number && pickValue_ < 0) { showNotice("Pick a number first."); return; }
    if (info_.input == InputKind::Letter && pickValue_ < 0) { showNotice("Pick a letter first."); return; }
    if (info_.input == InputKind::Column) row = 0;

    if (!session_->play(row, col, pickValue_)) {
        if (info_.id == GameId::Memory)
            showNotice("Invalid move - that cell is already taken. Try again.");
        else if (info_.input == InputKind::Column)
            showNotice("Invalid move - that column is full.");
        else
            showNotice("Invalid move. Try again.");
        return;
    }
    notice_->clear();
    clearPick();
    refresh();
}

void GameWindow::aiMove() {
    if (!session_->in_progress() || session_->current_is_human()) return;
    if (!session_->step_ai()) {
        turn_->setText("The computer has no valid move.");
        return;
    }
    notice_->clear();
    refresh();
}

void GameWindow::showGameOver() {
    if (session_->in_progress()) return;   // a new game was started meanwhile
    QMessageBox box(this);
    box.setWindowTitle("Game over");
    box.setText(session_->status_message());
    auto* again = box.addButton("Play again", QMessageBox::AcceptRole);
    auto* menu = box.addButton("Back to menu", QMessageBox::RejectRole);
    box.exec();
    if (box.clickedButton() == again) newGame();
    else if (box.clickedButton() == menu) close();
}
