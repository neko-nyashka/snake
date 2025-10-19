#include <QApplication>

#include "../../../brick_game/snake/model/model.h"
#include "mainwindow.h"

int main(int argc, char* argv[]) {
  QApplication app(argc, argv);

  MainWindow window;
  window.setWindowTitle("Snake");
  window.show();

  return app.exec();
}
