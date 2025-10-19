#ifndef BOARD_H
#define BOARD_H

#include <QFont>
#include <QPainter>
#include <QWidget>

#include "../../../brick_game/both/game.h"
#include "../../../brick_game/snake/model/model.h"
#include "../../../brick_game/tetris/backend.h"
extern "C" {
#include "../../../brick_game/both/game.h"
#include "../../../brick_game/tetris/backend.h"
}
class board : public QWidget {
  Q_OBJECT
 public:
  explicit board(QWidget* parent = nullptr);
  QSize sizeHint() const override;
  void SetParams(int cols, int rows, int cell, int gap);
  void setGameInfo(const GameInfo_t& gi);

 private:
  int cols_;
  int rows_;
  int cell_;
  int gap_;
  GameInfo_t gi_{};

 protected:
  void paintEvent(QPaintEvent* event) override;

 signals:
};

#endif
