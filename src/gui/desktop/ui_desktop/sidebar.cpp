#include "sidebar.h"

sidebar::sidebar(QWidget* parent) : QWidget(parent) {}

void sidebar::setGameInfo(GameInfo_t& gi) {
  gi_ = gi;
  update();
}

QSize sidebar::sizeHint() const { return QSize(200, 300); }

void sidebar::paintEvent(QPaintEvent* event) {
  Q_UNUSED(event);
  QPainter p(this);
  p.fillRect(rect(), QColor(20, 20, 20));

  p.setPen(Qt::white);
  p.setFont(QFont("Menlo", 14));

  int y = 30;
  p.drawText(10, y, QString("level: %1").arg(gi_.level));
  y += 30;
  p.drawText(10, y, QString("score: %1").arg(gi_.score));
  y += 30;
  p.drawText(10, y, QString("high score: %1").arg(gi_.high_score));

  if (gi_.next) {
    y += 40;
    p.drawText(10, y, "next:");

    int cell = 20;
    int startX = 10;
    int startY = y + 20;

    for (int i = 0; i < FIGURE_SIZE; i++) {
      for (int j = 0; j < FIGURE_SIZE; j++) {
        if (gi_.next[i][j] > 0) {
          QRect r(startX + j * cell, startY + i * cell, cell - 2, cell - 2);
          int v = gi_.next[i][j];
          if (v == 1)
            p.fillRect(r, QColor(202, 255, 191));
          else if (v == 2)
            p.fillRect(r, QColor(255, 200, 221));
          else if (v == 3)
            p.fillRect(r, QColor(186, 225, 255));
          else if (v == 4)
            p.fillRect(r, QColor(255, 255, 186));
          else if (v == 5)
            p.fillRect(r, QColor(255, 223, 186));
          else if (v == 6)
            p.fillRect(r, QColor(221, 186, 255));
          else if (v == 7)
            p.fillRect(r, QColor(186, 255, 252));
          else
            p.fillRect(r, QColor(220, 220, 220));
          p.setPen(Qt::black);
          p.drawRect(r);
        }
      }
    }
  }
}
