#include "board.h"

board::board(QWidget* parent) : QWidget{parent} {
  setFocusPolicy(Qt::StrongFocus);
}

QSize board::sizeHint() const {
  const int w = cols_ * (cell_ + gap_) + gap_;
  const int h = rows_ * (cell_ + gap_) + gap_;
  return {w, h};
}

void board::SetParams(int cols, int rows, int cell, int gap) {
  this->cols_ = cols;
  this->rows_ = rows;
  this->cell_ = cell;
  this->gap_ = gap;

  updateGeometry();
}

void board::setGameInfo(const GameInfo_t& gi) {
  gi_ = gi;
  update();
}

void board::paintEvent(QPaintEvent* event) {
  Q_UNUSED(event);
  QPainter p(this);

  p.fillRect(rect(), QColor(20, 20, 20));

  if (gi_.field == nullptr) {
    QRect r(gap_, gap_, cell_, cell_);
    for (int y = 0; y < rows_; ++y) {
      for (int x = 0; x < cols_; ++x) {
        r.moveTo(gap_ + x * (cell_ + gap_), gap_ + y * (cell_ + gap_));
        if (gap_) {
          p.setPen(QColor(20, 20, 20));
          p.drawRect(r);
        }
      }
    }
    return;
  }

  QRect r(gap_, gap_, cell_, cell_);
  for (int y = 0; y < rows_; ++y) {
    for (int x = 0; x < cols_; ++x) {
      r.moveTo(gap_ + x * (cell_ + gap_), gap_ + y * (cell_ + gap_));

      int v = 0;
      if (y >= 0 && y < FIELD_HEIGHT && x >= 0 && x < FIELD_WIDTH) {
        v = gi_.field[y][x];
      }

      if (v > 0) {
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
      }

      if (gap_) {
        p.setPen(QColor(20, 20, 20));
        p.drawRect(r);
      }
    }
  }

  if (gi_.pause == 1) {
    p.setPen(Qt::white);
    p.setFont(QFont("Menlo", 24));
    p.drawText(rect(), Qt::AlignCenter, "PAUSED");
  }

  if (gi_.pause == 2) {
    p.setPen(Qt::white);
    p.setFont(QFont("Menlo", 24));
    p.drawText(rect(), Qt::AlignCenter, "GAME OVER");
  }
}
