#include "mainwindow.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)

{
  field = new board(this);
  field->SetParams(10, 20, 24, 1);

  info = new sidebar(this);

  auto* container = new QWidget(this);
  auto* layout = new QHBoxLayout(container);

  layout->addWidget(field);
  layout->addWidget(info);

  container->setLayout(layout);

  resize(540, 527);

  setCentralWidget(container);
  setWindowTitle("BrickGame");

  gi = updateCurrentState();
  field->setGameInfo(gi);

  timer = new QTimer(this);
  userInput(Start, false);
  connect(timer, &QTimer::timeout, this, [this]() { userInput(Start, false); });
  timer->start(gi.speed);

  timer2 = new QTimer(this);
  userInput(Start, false);
  connect(timer2, &QTimer::timeout, this, [this]() {
    gi = updateCurrentState();
    field->setGameInfo(gi);
    info->setGameInfo(gi);
  });
  timer2->start(80);
}

void MainWindow::keyPressEvent(QKeyEvent* ev) {
  UserAction_t act = Start;
  switch (ev->key()) {
    case Qt::Key_Left:
      act = Left;
      break;
    case Qt::Key_Right:
      act = Right;
      break;
    case Qt::Key_Down:
      act = Down;
      break;
    case Qt::Key_Up:
      act = Up;
      break;
    case Qt::Key_Z:
      act = Action;
      break;
    case Qt::Key_P:
      act = Pause;
      break;
    case Qt::Key_Escape:
      act = Terminate;
      break;
  }

  userInput(act, false);
}

MainWindow::~MainWindow() {}
