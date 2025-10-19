#ifndef MODEL_H
#define MODEL_H
#include <chrono>
#include <fstream>
#include <iostream>
#include <list>
#include <random>

#include "../../both/game.h"

#define FIELD_WIDTH 10
#define FIELD_HEIGHT 20

namespace s21 {

enum States { STATE_START, STATE_MOVING, STATE_PAUSE, STATE_GAME_OVER };
class Snake {
 private:
  std::list<std::pair<int, int>> body;
  UserAction_t direction;
  int turned = 1;
  std::pair<int, int> apple;

 public:
  Snake();
  ~Snake() = default;
  void setApple();
  void setApple(std::pair<int, int> apple_);
  std::pair<int, int> getApple() const;
  void setDirection(UserAction_t direction_);
  UserAction_t getDirection() const;
  std::list<std::pair<int, int>> getBody() const;
  void setTurn(int t);
  void setBody(std::list<std::pair<int, int>> body_);
  friend class GameModel;
};

class GameModel {
 private:
  Snake snake;
  States state;
  GameInfo_t info;

 public:
  GameModel();
  ~GameModel();

  GameInfo_t* getGameInfo();
  int checkCollision();
  void movingHandler(UserAction_t action);
  void movingSnake();
  void drawSnake();
  void drawApple();
  void handleWallCollision(const std::pair<int, int>& head);
  void updateSnakeBody(const std::pair<int, int>& new_head);
  void handleAppleCollision(const std::pair<int, int>& new_head);
  void handleSelfCollisionOrDraw();
  void clearApple();
  void clearSnake();
  void changePosition();
  void defineDirection(std::pair<int, int>* new_head);
  Snake getSnake() const;
  States getState() const;
  void setState(States state_);
  void setSnake(Snake snake_);
  friend void processUserInput(GameModel* gm, UserAction_t action);
};

GameModel* getGameModel();
void saveHighScore(int score);

}  // namespace s21

#endif