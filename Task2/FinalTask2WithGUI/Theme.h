#pragma once
#include <QColor>
#include <QString>

namespace Theme {

inline const QColor bg        {0x12, 0x14, 0x1c};
inline const QColor surface   {0x1c, 0x20, 0x30};
inline const QColor surface2  {0x26, 0x2b, 0x40};
inline const QColor surfaceHi {0x33, 0x39, 0x55};
inline const QColor border    {0x2f, 0x35, 0x50};
inline const QColor text      {0xe8, 0xea, 0xf2};
inline const QColor muted     {0x8f, 0x96, 0xb3};
inline const QColor player1   {0x5a, 0xa9, 0xff};   // X, S, odd numbers
inline const QColor player2   {0xff, 0x8a, 0x5b};   // O, U, even numbers
inline const QColor good      {0x4a, 0xde, 0x80};
inline const QColor danger    {0xf8, 0x71, 0x71};
inline const QColor boardBlue {0x2b, 0x4a, 0xa8};

inline QString css(const QColor& c) { return c.name(); }

inline QString styleSheet() {
    return QString(R"(
        QWidget { background: %1; color: %2; font-size: 14px; }
        QLabel { background: transparent; }
        QLineEdit, QComboBox {
            background: %3; border: 1px solid %4; border-radius: 8px; padding: 7px 10px;
            selection-background-color: %5;
        }
        QLineEdit:focus, QComboBox:focus { border: 1px solid %5; }
        QComboBox QAbstractItemView { background: %3; border: 1px solid %4; selection-background-color: %6; }
        QPushButton {
            background: %3; border: 1px solid %4; border-radius: 8px; padding: 8px 16px; font-weight: 600;
        }
        QPushButton:hover { background: %6; }
        QPushButton:pressed { background: %4; }
        QPushButton:disabled { color: %7; background: %8; border-color: %8; }
        QPushButton#primary { background: %5; border: none; color: #0b1020; }
        QPushButton#primary:hover { background: #7bbcff; }
        QPushButton#pick { padding: 0; min-width: 34px; min-height: 34px; border-radius: 8px; }
        QPushButton#pick:checked { background: %5; color: #0b1020; border-color: %5; }
        QPushButton#card { text-align: left; padding: 0; border-radius: 14px; background: %8; }
        QPushButton#card:hover { background: %6; border-color: %5; }
        QMessageBox { background: %1; }
    )")
        .arg(css(bg), css(text), css(surface2), css(border), css(player1))
        .arg(css(surfaceHi), css(muted), css(surface));
}

} // namespace Theme
