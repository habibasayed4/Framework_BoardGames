#pragma once
#include <QWidget>
#include <QString>
#include <vector>
#include "GameSession.h"

// Custom painted board. Draws a normal grid (also used for the pyramid, whose
// blocked cells are "#"), the rotated diamond board and the Four in a Row frame.
class BoardView : public QWidget {
    Q_OBJECT
public:
    explicit BoardView(BoardStyle style, QWidget* parent = nullptr);

    void setCells(std::vector<std::vector<QString>> cells);
    void setInteractive(bool on);

    QSize sizeHint() const override { return QSize(560, 560); }
    QSize minimumSizeHint() const override { return QSize(340, 300); }

signals:
    void cellClicked(int row, int col);

protected:
    void paintEvent(QPaintEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
    void leaveEvent(QEvent*) override;

private:
    struct Layout {
        double cell = 0;      // grid / connect4: cell size, diamond: unit u
        QPointF origin;       // grid / connect4: top-left of the board, diamond: centre
    };

    Layout layout() const;
    QPointF cellCenter(int r, int c, const Layout& l) const;
    bool hit(const QPoint& p, int& row, int& col) const;
    bool blocked(int r, int c) const;
    bool isEmpty(int r, int c) const;

    void drawMark(QPainter& p, const QPointF& center, double size, const QString& t) const;

    BoardStyle style_;
    std::vector<std::vector<QString>> cells_;
    bool interactive_ = false;
    int hoverRow_ = -1;
    int hoverCol_ = -1;
};
