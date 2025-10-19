/**
 * @file model.cpp
 * @brief Реализация игровой модели для игры "Змейка".
 *
 * Этот файл содержит логику перемещения змейки, генерации яблок, обработки
 * столкновений, и управления состоянием игры. Используется как бэкенд,
 * взаимодействующий с фронтендом через контроллер.
 */

#include "model.h"

namespace s21 {

/**
 * @brief Сохраняет рекордный счёт в файл.
 * @param score Значение счёта для сохранения.
 */
void saveHighScore(int score) {
  std::ofstream file("record_snake.txt");
  if (file) {
    file << score;
    file.close();
  }
}

/**
 * @brief Очищает текущее положение змейки с игрового поля.
 */
void GameModel::clearSnake() {
  for (auto it = snake.body.begin(); it != snake.body.end(); ++it) {
    int x = (*it).first;
    int y = (*it).second;
    if (x >= 0 && x < FIELD_WIDTH && y >= 0 && y < FIELD_HEIGHT) {
      info.field[y][x] = 0;
    }
  }
}
/**
 * @brief Возвращает змейку.
 */
Snake GameModel::getSnake() const { return this->snake; }

/**
 * @brief Отрисовывает змейку на игровом поле.
 */
void GameModel::drawSnake() {
  for (auto it = snake.body.begin(); it != snake.body.end(); ++it) {
    int x = (*it).first;
    int y = (*it).second;
    if (x >= 0 && x < FIELD_WIDTH && y >= 0 && y < FIELD_HEIGHT) {
      info.field[y][x] = 1;
    }
  }
}

/**
 * @brief Отрисовывает яблоко на игровом поле.
 */
void GameModel::drawApple() {
  info.field[snake.apple.second][snake.apple.first] = 2;
}

/**
 * @brief Удаляет яблоко с игрового поля.
 */
void GameModel::clearApple() {
  info.field[snake.apple.second][snake.apple.first] = 0;
}

/**
 * @brief Определяет новую позицию головы змейки в зависимости от направления.
 * @param new_head Указатель на координаты, в которые должна переместиться
 * голова змейки.
 */
void GameModel::defineDirection(std::pair<int, int>* new_head) {
  switch (snake.direction) {
    case Left:
      new_head->first -= 1;
      snake.turned = 1;
      break;
    case Right:
      new_head->first += 1;
      snake.turned = 1;
      break;
    case Up:
      new_head->second -= 1;
      snake.turned = 0;
      break;
    case Down:
      new_head->second += 1;
      snake.turned = 0;
      break;
    default:
      break;
  }
}

/**
 * @brief Выполняет обновление позиции змейки и игрового состояния.
 */
void GameModel::changePosition() {
  if (state != STATE_MOVING) return;

  clearSnake();
  clearApple();

  std::pair<int, int> head = snake.body.front();

  handleWallCollision(head);

  std::pair<int, int> new_head = head;
  defineDirection(&new_head);
  updateSnakeBody(new_head);
  handleAppleCollision(new_head);
  handleSelfCollisionOrDraw();
}

/**
 * @brief Проверяет столкновение со стеной.
 * @param head Координаты головы змейки.
 */
void GameModel::handleWallCollision(const std::pair<int, int>& head) {
  if (head.first < 0 || head.first >= FIELD_WIDTH || head.second < 0 ||
      head.second >= FIELD_HEIGHT) {
    state = STATE_GAME_OVER;
    info.pause = 2;
  }
}

/**
 * @brief Обновляет тело змейки после движения.
 * @param new_head Новая позиция головы.
 */
void GameModel::updateSnakeBody(const std::pair<int, int>& new_head) {
  snake.body.push_front(new_head);
  if (new_head != snake.apple) {
    snake.body.pop_back();
  }
}

/**
 * @brief Обрабатывает поедание яблока.
 * @param new_head Новая позиция головы.
 */
void GameModel::handleAppleCollision(const std::pair<int, int>& new_head) {
  if (new_head == snake.apple) {
    snake.setApple();
    info.score++;
    info.high_score = std::max(info.score, info.high_score);
    saveHighScore(info.high_score);
    info.level = (info.score / 5 + 1) % 11;
    if (info.level < 10) info.speed -= 8;
  }
}

/**
 * @brief Проверяет самопересечение и перерисовывает поле.
 */
void GameModel::handleSelfCollisionOrDraw() {
  if (checkCollision()) {
    state = STATE_GAME_OVER;
    info.pause = 2;
  } else {
    drawSnake();
    drawApple();
  }
}

/**
 * @brief Проверяет, произошло ли столкновение змейки со стеной или самой собой.
 * @return 1 если произошло столкновение, иначе 0.
 */
int GameModel::checkCollision() {
  std::pair<int, int> head = snake.body.front();
  int res = 0;
  if (snake.body.empty()) {
    res = 1;
  }
  if (head.first < 0 || head.first >= FIELD_WIDTH || head.second < 0 ||
      head.second >= FIELD_HEIGHT) {
    res = 1;
  }

  auto it = snake.body.begin();
  ++it;
  for (; it != snake.body.end() && !res; ++it) {
    if (head == *it) {
      res = 1;
    }
  }

  return res;
}

/**
 * @brief Выполняет движение змейки и обновление состояния игры.
 */
void GameModel::movingSnake() {
  if (state == STATE_MOVING) {
    clearSnake();
    changePosition();
    if (!checkCollision()) {
      drawSnake();
      drawApple();
    } else {
      state = STATE_GAME_OVER;
      info.pause = 2;
    }
  }
}

/**
 * @brief Обрабатывает пользовательский ввод во время движения игры.
 * @param action Действие, полученное от пользователя.
 */
void GameModel::movingHandler(UserAction_t action) {
  if (action == Left && snake.direction != Right && !snake.turned) {
    snake.direction = Left;
  } else if (action == Right && snake.direction != Left && !snake.turned) {
    snake.direction = Right;
  } else if (action == Up && snake.direction != Down && snake.turned) {
    snake.direction = Up;
  } else if (action == Down && snake.direction != Up && snake.turned) {
    snake.direction = Down;
  } else if (action == Pause) {
    state = STATE_PAUSE;
    info.pause = 1;
  } else if (action == Terminate) {
    state = STATE_GAME_OVER;
    info.pause = 2;
  } else if (action == Start) {
    movingSnake();
  }
}

/**
 * @brief Обрабатывает действия пользователя и изменяет состояние модели.
 * @param gm Указатель на объект игровой модели.
 * @param action Действие пользователя.
 */
void processUserInput(GameModel* gm, UserAction_t action) {
  if (gm->state == STATE_START) {
    gm->drawSnake();
    gm->drawApple();
    gm->state = STATE_MOVING;
  } else if (gm->state == STATE_MOVING) {
    gm->movingHandler(action);
  } else if (gm->state == STATE_PAUSE) {
    if (action == Pause) {
      gm->state = STATE_MOVING;
      gm->info.pause = 0;
    }
  } else if (gm->state == STATE_GAME_OVER) {
    gm->info.pause = 2;
    action = Terminate;
  }
}

/**
 * @brief Конструктор класса GameModel. Инициализирует поле, счёт и начальные
 * параметры игры.
 */
GameModel::GameModel() {
  info.level = 1;
  info.score = 0;
  info.high_score = 0;
  info.speed = 500;
  info.pause = 0;
  info.next = nullptr;
  state = STATE_START;
  snake = Snake();

  info.field = new int*[FIELD_HEIGHT];
  for (int i = 0; i < FIELD_HEIGHT; ++i) {
    info.field[i] = new int[FIELD_WIDTH]{0};
  }

  std::ifstream file("record_snake.txt");
  if (file) {
    if (!(file >> info.high_score)) {
      info.high_score = 0;
    }
    file.close();
  }

  snake.direction = Right;
}

/**
 * @brief Возвращает указатель на глобальный экземпляр модели игры.
 * @return Указатель на GameModel.
 */
GameModel* getGameModel() {
  static GameModel* gm = new GameModel();
  return gm;
}
/**
 * @brief Возвращает текущее состояние игры.
 * @return Поле структуры States.
 */
States GameModel::getState() const { return this->state; }

/**
 * @brief Устанавливает текущее состояние игры.
 */
void GameModel::setState(States state_) { this->state = state_; }

/**
 * @brief Устанавливает змейку.
 */
void GameModel::setSnake(Snake snake_) { this->snake = snake_; }
/**
 * @brief Возвращает указатель на структуру с текущей информацией об игре.
 * @return Указатель на GameInfo_t.
 */
GameInfo_t* GameModel::getGameInfo() { return &info; }

/**
 * @brief Возвращает копию текущего состояния игры.
 * @return Структура GameInfo_t.
 */
GameInfo_t updateCurrentState() {
  GameModel* gm = getGameModel();
  return *(gm->getGameInfo());
}

/**
 * @brief Конструктор змейки. Устанавливает начальное положение тела и яблока.
 */
Snake::Snake() {
  direction = Right;
  turned = 0;
  body.push_back({1, 10});
  body.push_back({4, 10});
  body.push_back({3, 10});
  body.push_back({2, 10});
  apple = {8, 10};
}

/**
 * @brief Возвращает координаты текущего яблока.
 * @return Пара координат (x, y).
 */
std::pair<int, int> Snake::getApple() const { return this->apple; }

/**
 * @brief Возвращает координаты тела змейки.
 * @return Лист координат (x, y).
 */
std::list<std::pair<int, int>> Snake::getBody() const { return this->body; }

/**
 * @brief Устанавливает координаты тела змейки.
 */
void Snake::setBody(std::list<std::pair<int, int>> body_) {
  this->body = body_;
}

/**
 * @brief Устанавливает флаг поворота змейки.
 */
void Snake::setTurn(int t) { this->turned = t; }

/**
 * @brief Устанавливает текущее направление змейки.
 */
void Snake::setDirection(UserAction_t direction_) {
  this->direction = direction_;
}

/**
 * @brief Возвращает текущее направление змейки.
 * @return Направление типа UserAction_t.
 */
UserAction_t Snake::getDirection() const { return this->direction; }
/**
 * @brief Устанавливает новое случайное положение яблока на свободной клетке.
 */
void Snake::setApple() {
  int free_cells = FIELD_HEIGHT * FIELD_WIDTH - body.size();
  auto now = std::chrono::high_resolution_clock::now();
  auto micro = std::chrono::time_point_cast<std::chrono::microseconds>(now);
  std::mt19937 m(micro.time_since_epoch().count());

  int free_ind = m() % free_cells;
  int cur_ind = 0, found = 0;

  // Отметим текущие клетки тела на поле
  for (auto it = body.begin(); it != body.end(); ++it) {
    getGameModel()->getGameInfo()->field[(*it).second][(*it).first] = 1;
  }

  // Поиск свободной клетки
  for (int i = 0; i < FIELD_HEIGHT && !found; ++i) {
    for (int j = 0; j < FIELD_WIDTH && !found; ++j) {
      if (getGameModel()->getGameInfo()->field[i][j] == 0) {
        if (cur_ind == free_ind) {
          apple = {j, i};
          found = 1;
        }
        ++cur_ind;
      }
    }
  }
}

/**
 * @brief Устанавливает новое  положение яблока.
 */
void Snake::setApple(std::pair<int, int> apple_) { this->apple = apple_; }

/**
 * @brief Деструктор GameModel. Освобождает память, выделенную под игровое поле.
 */
GameModel::~GameModel() {
  if (info.field) {
    for (int i = 0; i < FIELD_HEIGHT; ++i) {
      delete[] info.field[i];
    }
    delete[] info.field;
    info.field = nullptr;
  }
}

}  // namespace s21
