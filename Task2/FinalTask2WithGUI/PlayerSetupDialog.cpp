#include "PlayerSetupDialog.h"
#include "Theme.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

PlayerSetupDialog::PlayerSetupDialog(const GameInfo& info, QWidget* parent) : QDialog(parent) {
    setWindowTitle(info.title);
    setModal(true);
    setMinimumWidth(460);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(26, 24, 26, 22);
    root->setSpacing(14);

    auto* title = new QLabel(info.title);
    title->setStyleSheet("font-size: 22px; font-weight: 700;");
    root->addWidget(title);

    auto* rules = new QLabel(info.rules);
    rules->setWordWrap(true);
    rules->setStyleSheet(QString("color: %1;").arg(Theme::css(Theme::muted)));
    root->addWidget(rules);
    root->addSpacing(6);

    for (int i = 0; i < 2; ++i) {
        auto* row = new QHBoxLayout;
        row->setSpacing(10);

        auto* badge = new QLabel(info.badge[i]);
        badge->setAlignment(Qt::AlignCenter);
        badge->setMinimumWidth(56);
        badge->setStyleSheet(QString("font-weight: 700; border-radius: 8px; padding: 8px 6px; "
                                     "background: %1; color: #0b1020;")
                                 .arg(Theme::css(i == 0 ? Theme::player1 : Theme::player2)));
        row->addWidget(badge);

        name_[i] = new QLineEdit(QString("Player %1").arg(i + 1));
        name_[i]->setPlaceholderText(QString("Player %1 name").arg(i + 1));
        name_[i]->setMaxLength(24);
        row->addWidget(name_[i], 1);

        type_[i] = new QComboBox;
        type_[i]->addItem("Human");
        type_[i]->addItem("Random computer");
        row->addWidget(type_[i]);

        root->addLayout(row);
    }

    root->addSpacing(8);

    auto* buttons = new QHBoxLayout;
    buttons->addStretch(1);
    auto* cancel = new QPushButton("Cancel");
    auto* start = new QPushButton("Start game");
    start->setObjectName("primary");
    start->setDefault(true);
    buttons->addWidget(cancel);
    buttons->addWidget(start);
    root->addLayout(buttons);

    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(start, &QPushButton::clicked, this, &QDialog::accept);
}

std::array<PlayerConfig, 2> PlayerSetupDialog::players() const {
    std::array<PlayerConfig, 2> out;
    for (int i = 0; i < 2; ++i) {
        out[i].name = name_[i]->text().trimmed();
        out[i].computer = type_[i]->currentIndex() == 1;
    }
    return out;
}
