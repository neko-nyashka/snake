#include <QApplication>

#include "../../../brick_game/tetris/backend.h"
#include "mainwindow.h"

int main(int argc, char* argv[]) {
  QApplication app(argc, argv);

  MainWindow window;
  window.setWindowTitle("Tetris");
  window.show();

  return app.exec();
}
