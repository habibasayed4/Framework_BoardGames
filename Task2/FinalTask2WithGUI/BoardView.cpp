#include "BoardView.h"
#include "Theme.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPolygonF>
#include <algorithm>
#include <cmath>

namespace {

QPoint eventPos(QMouseEvent* e) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return e->position().toPoint();
#else
    return e->pos();
#endif
}

QColor colorFor(const QString& t) {
    if (t == "X" || t == "S") return Theme::player1;
    if (t == "O" || t == "U") return Theme::player2;
    bool ok = false;
    const int n = t.toInt(&ok);
    if (ok) return (n % 2 == 1) ? Theme::player1 : Theme::player2;   // odd = player 1, even = player 2
    return Theme::text;
}

// Diamond board: matrix cell (i, j)  ->  screen grid position (row, col)
// (the inverse of the mapping used by DiamondUI::display_board_matrix)
void diamondPos(int i, int j, int& row, int& col) {
    row = i + 4 - j;
    col = i + j - 4;
}

} // namespace

BoardView::BoardView(BoardStyle style, QWidget* parent) : QWidget(parent), style_(style) {
    setMouseTracking(true);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void BoardView::setCells(std::vector<std::vector<QString>> cells) {
    cells_ = std::move(cells);
    update();
}

void BoardView::setInteractive(bool on) {
    interactive_ = on;
    if (!on) { hoverRow_ = hoverCol_ = -1; unsetCursor(); }
    update();
}

bool BoardView::blocked(int r, int c) const {
    return cells_[r][c] == "#";
}

bool BoardView::isEmpty(int r, int c) const {
    return cells_[r][c].isEmpty();
}

BoardView::Layout BoardView::layout() const {
    Layout l;
    const double pad = 14;
    const double aw = width() - 2 * pad;
    const double ah = height() - 2 * pad;
    const int R = static_cast<int>(cells_.size());
    const int C = R ? static_cast<int>(cells_[0].size()) : 1;

    if (style_ == BoardStyle::Diamond) {
        l.cell = std::min(aw, ah) / 10.0;                       // unit u
        l.origin = QPointF(width() / 2.0, height() / 2.0);
    } else {
        l.cell = std::min(aw / C, ah / R);
        l.origin = QPointF((width() - l.cell * C) / 2.0, (height() - l.cell * R) / 2.0);
    }
    return l;
}

QPointF BoardView::cellCenter(int r, int c, const Layout& l) const {
    if (style_ == BoardStyle::Diamond) {
        int row, col;
        diamondPos(r, c, row, col);
        return QPointF(l.origin.x() + col * l.cell, l.origin.y() + (row - 4) * l.cell);
    }
    return QPointF(l.origin.x() + (c + 0.5) * l.cell, l.origin.y() + (r + 0.5) * l.cell);
}

bool BoardView::hit(const QPoint& pt, int& row, int& col) const {
    if (cells_.empty()) return false;
    const Layout l = layout();
    const int R = static_cast<int>(cells_.size());
    const int C = static_cast<int>(cells_[0].size());

    if (style_ == BoardStyle::Connect4) {
        const double x = pt.x() - l.origin.x();
        const double y = pt.y() - l.origin.y();
        if (x < 0 || y < 0 || x >= l.cell * C || y >= l.cell * R) return false;
        col = static_cast<int>(x / l.cell);
        row = static_cast<int>(y / l.cell);
        return true;
    }

    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (blocked(r, c)) continue;
            const QPointF ctr = cellCenter(r, c, l);
            bool inside;
            if (style_ == BoardStyle::Diamond) {
                inside = std::abs(pt.x() - ctr.x()) + std::abs(pt.y() - ctr.y()) <= l.cell * 0.93;
            } else {
                inside = std::abs(pt.x() - ctr.x()) <= l.cell / 2 - 3 &&
                         std::abs(pt.y() - ctr.y()) <= l.cell / 2 - 3;
            }
            if (inside) { row = r; col = c; return true; }
        }
    }
    return false;
}

void BoardView::drawMark(QPainter& p, const QPointF& ctr, double size, const QString& t) const {
    if (t.isEmpty()) return;
    const QColor col = colorFor(t);
    p.save();
    if (t == "X") {
        QPen pen(col, std::max(4.0, size * 0.16), Qt::SolidLine, Qt::RoundCap);
        p.setPen(pen);
        const double h = size * 0.30;
        p.drawLine(QPointF(ctr.x() - h, ctr.y() - h), QPointF(ctr.x() + h, ctr.y() + h));
        p.drawLine(QPointF(ctr.x() - h, ctr.y() + h), QPointF(ctr.x() + h, ctr.y() - h));
    } else if (t == "O") {
        QPen pen(col, std::max(4.0, size * 0.15));
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        const double r = size * 0.30;
        p.drawEllipse(ctr, r, r);
    } else {
        QFont f = p.font();
        f.setBold(true);
        f.setPixelSize(std::max(12, static_cast<int>(size * 0.62)));
        p.setFont(f);
        p.setPen(col);
        const QRectF rc(ctr.x() - size, ctr.y() - size, size * 2, size * 2);
        p.drawText(rc, Qt::AlignCenter, t);
    }
    p.restore();
}

void BoardView::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), Theme::bg);
    if (cells_.empty()) return;

    const Layout l = layout();
    const int R = static_cast<int>(cells_.size());
    const int C = static_cast<int>(cells_[0].size());

    // ---------------------------------------------------------------- Four in a Row
    if (style_ == BoardStyle::Connect4) {
        const QRectF frame(l.origin.x(), l.origin.y(), l.cell * C, l.cell * R);
        p.setPen(Qt::NoPen);
        p.setBrush(Theme::boardBlue);
        p.drawRoundedRect(frame.adjusted(-6, -6, 6, 6), 16, 16);

        if (interactive_ && hoverCol_ >= 0) {
            p.setBrush(QColor(255, 255, 255, 38));
            p.drawRoundedRect(QRectF(frame.x() + hoverCol_ * l.cell, frame.y(), l.cell, frame.height()), 10, 10);
        }

        const double d = l.cell * 0.80;
        for (int r = 0; r < R; ++r) {
            for (int c = 0; c < C; ++c) {
                const QPointF ctr = cellCenter(r, c, l);
                const QString& t = cells_[r][c];
                QColor fill = Theme::bg;
                if (t == "X") fill = QColor(0xef, 0x44, 0x44);
                else if (t == "O") fill = QColor(0xfa, 0xcc, 0x15);
                p.setBrush(fill);
                p.drawEllipse(ctr, d / 2, d / 2);
                if (!t.isEmpty()) {            // little highlight to look like a disc
                    p.setBrush(QColor(255, 255, 255, 50));
                    p.drawEllipse(ctr - QPointF(d * 0.12, d * 0.12), d * 0.22, d * 0.22);
                }
            }
        }
        return;
    }

    // ---------------------------------------------------------------- Diamond
    if (style_ == BoardStyle::Diamond) {
        const double hd = l.cell * 0.93;
        for (int i = 0; i < R; ++i) {
            for (int j = 0; j < C; ++j) {
                const QPointF ctr = cellCenter(i, j, l);
                QPolygonF poly;
                poly << QPointF(ctr.x(), ctr.y() - hd) << QPointF(ctr.x() + hd, ctr.y())
                     << QPointF(ctr.x(), ctr.y() + hd) << QPointF(ctr.x() - hd, ctr.y());
                const bool hov = interactive_ && i == hoverRow_ && j == hoverCol_ && isEmpty(i, j);
                p.setPen(QPen(Theme::border, 1.5));
                p.setBrush(hov ? Theme::surfaceHi : Theme::surface2);
                p.drawPolygon(poly);
                drawMark(p, ctr, hd * 1.0, cells_[i][j]);
            }
        }
        return;
    }

    // ---------------------------------------------------------------- Grid (and pyramid)
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            if (blocked(r, c)) continue;
            const QPointF ctr = cellCenter(r, c, l);
            const QRectF rc(ctr.x() - l.cell / 2 + 4, ctr.y() - l.cell / 2 + 4, l.cell - 8, l.cell - 8);
            const bool hov = interactive_ && r == hoverRow_ && c == hoverCol_ && isEmpty(r, c);
            p.setPen(QPen(Theme::border, 1.5));
            p.setBrush(hov ? Theme::surfaceHi : Theme::surface2);
            p.drawRoundedRect(rc, 14, 14);
            drawMark(p, ctr, l.cell * 0.78, cells_[r][c]);
        }
    }
}

void BoardView::mouseMoveEvent(QMouseEvent* e) {
    if (!interactive_) return;
    int r = -1, c = -1;
    const bool over = hit(eventPos(e), r, c);
    if (!over) { r = c = -1; }
    if (style_ == BoardStyle::Connect4) r = -1;     // only the column matters
    if (r != hoverRow_ || c != hoverCol_) {
        hoverRow_ = r;
        hoverCol_ = c;
        update();
    }
    setCursor(over ? Qt::PointingHandCursor : Qt::ArrowCursor);
}

void BoardView::mousePressEvent(QMouseEvent* e) {
    if (!interactive_ || e->button() != Qt::LeftButton) return;
    int r, c;
    if (hit(eventPos(e), r, c)) emit cellClicked(r, c);
}

void BoardView::leaveEvent(QEvent*) {
    hoverRow_ = hoverCol_ = -1;
    update();
}
