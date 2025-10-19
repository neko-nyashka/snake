#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QHBoxLayout>
#include <QKeyEvent>
#include <QMainWindow>
#include <QTimer>

#include "../../../brick_game/both/game.h"
#include "board.h"
#include "sidebar.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
  Q_OBJECT

 public:
  MainWindow(QWidget* parent = nullptr);
  ~MainWindow();

 protected:
  void keyPressEvent(QKeyEvent* ev) override;

 private:
  board* field;
  sidebar* info;
  QTimer* timer;
  QTimer* timer2;
  GameInfo_t gi;
};
#endif
