#ifndef SIDEBAR_H
#define SIDEBAR_H

#include <QFont>
#include <QPainter>
#include <QWidget>

#include "../../../brick_game/both/game.h"
#include "../../../brick_game/tetris/backend.h"
class sidebar : public QWidget {
  Q_OBJECT
 public:
  explicit sidebar(QWidget* parent = nullptr);

  void setGameInfo(GameInfo_t& gi);

  QSize sizeHint() const override;

 protected:
  void paintEvent(QPaintEvent* event) override;

 private:
  GameInfo_t gi_{};
};

#endif
