#include <gtest/gtest.h>

#include "../brick_game/both/game.h"
#include "../brick_game/snake/model/model.h"
using namespace s21;

TEST(Snake_Test, Constructor) {
  Snake s;
  EXPECT_EQ(s.getApple().first, 8);
  EXPECT_EQ(s.getApple().second, 10);
}

TEST(GameModel_Test, InitialValues) {
  GameModel gm;
  GameInfo_t* info = gm.getGameInfo();
  EXPECT_EQ(info->score, 0);
  EXPECT_EQ(info->level, 1);
  EXPECT_EQ(info->speed, 500);
  EXPECT_EQ(info->pause, 0);
  EXPECT_NE(info->field, nullptr);
}

TEST(GameModel_Test, DrawAndClearSnake) {
  GameModel gm;
  gm.drawSnake();
  auto pos = gm.getGameInfo()->field[10][4];
  EXPECT_EQ(pos, 1);

  gm.clearSnake();
  pos = gm.getGameInfo()->field[10][4];
  EXPECT_EQ(pos, 0);
}

TEST(GameModel_Test, DrawAndClearApple) {
  GameModel gm;
  gm.drawApple();
  auto pos = gm.getGameInfo()->field[10][8];
  EXPECT_EQ(pos, 2);

  gm.clearApple();
  pos = gm.getGameInfo()->field[10][8];
  EXPECT_EQ(pos, 0);
}

TEST(GameModel_Test, DefineDirection_Right) {
  GameModel gm;
  std::pair<int, int> head = {5, 5};
  Snake s;
  s.setDirection(Right);
  gm.setSnake(s);
  gm.defineDirection(&head);
  EXPECT_EQ(head.first, 6);
}

TEST(GameModel_Test, DefineDirection_Left) {
  GameModel gm;
  std::pair<int, int> head = {5, 5};
  Snake s;
  s.setDirection(Left);
  gm.setSnake(s);
  gm.defineDirection(&head);
  EXPECT_EQ(head.first, 4);
}

TEST(GameModel_Test, DefineDirection_Up) {
  GameModel gm;
  std::pair<int, int> head = {5, 5};
  Snake s;
  s.setDirection(Up);
  gm.setSnake(s);
  gm.defineDirection(&head);
  EXPECT_EQ(head.second, 4);
}

TEST(GameModel_Test, DefineDirection_Down) {
  GameModel gm;
  std::pair<int, int> head = {5, 5};
  Snake s;
  s.setDirection(Down);
  gm.setSnake(s);
  gm.defineDirection(&head);
}

TEST(GameModel_Test, CollisionWithWall) {
  GameModel gm;
  Snake s;
  s.setBody({{-1, 5}});
  gm.setSnake(s);
  EXPECT_EQ(gm.checkCollision(), 1);

  s.setBody({{FIELD_WIDTH, 5}});
  gm.setSnake(s);
  EXPECT_EQ(gm.checkCollision(), 1);

  s.setBody({{5, FIELD_HEIGHT}});
  gm.setSnake(s);
  EXPECT_EQ(gm.checkCollision(), 1);
}

TEST(GameModel_Test, CollisionWithSelf) {
  GameModel gm;
  Snake s;
  s.setBody({{5, 5}, {5, 5}});
  gm.setSnake(s);
  EXPECT_EQ(gm.checkCollision(), 1);
}

TEST(GameModel_Test, NoCollision) {
  GameModel gm;
  gm.getSnake().getBody().clear();
  gm.getSnake().getBody().push_front({5, 5});
  gm.getSnake().getBody().push_back({4, 5});
  EXPECT_EQ(gm.checkCollision(), 0);
}

TEST(GameModel_Test, AppleRespawn) {
  Snake s;
  s.setApple();
  auto apple = s.getApple();
  EXPECT_GE(apple.first, 0);
  EXPECT_LT(apple.first, FIELD_WIDTH);
  EXPECT_GE(apple.second, 0);
  EXPECT_LT(apple.second, FIELD_HEIGHT);
}

TEST(GameModel_Test, ScoreAndLevelIncrease) {
  GameModel gm;
  Snake s;
  s.setBody({{5, 5}});
  s.setApple({6, 5});
  s.setDirection(Right);
  gm.setState(STATE_MOVING);
  gm.setSnake(s);
  gm.changePosition();
  EXPECT_EQ(gm.getGameInfo()->score, 1);
  EXPECT_EQ(gm.getGameInfo()->level, 1);
}

TEST(GameModel_Test, GameOverOnCollision) {
  GameModel gm;
  Snake s;
  s.setBody({{-1, 0}});
  gm.setState(STATE_MOVING);
  gm.setSnake(s);
  gm.changePosition();
  EXPECT_EQ(gm.getGameInfo()->pause, 2);
  EXPECT_EQ(gm.getState(), STATE_GAME_OVER);
}

TEST(GameModel_Test, MoveHandler_PauseToggle) {
  GameModel gm;
  gm.setState(STATE_MOVING);
  gm.movingHandler(Pause);
  EXPECT_EQ(gm.getState(), STATE_PAUSE);
  gm.movingHandler(Pause);
  EXPECT_EQ(gm.getState(), STATE_PAUSE);
}

TEST(GameModel_Test, MoveHandler_Terminate) {
  GameModel gm;
  gm.setState(STATE_MOVING);
  gm.movingHandler(Terminate);
  EXPECT_EQ(gm.getState(), STATE_GAME_OVER);
  EXPECT_EQ(gm.getGameInfo()->pause, 2);
}

TEST(GameModel_Test, processUserInput_Transitions) {
  GameModel gm;
  gm.setState(STATE_START);
  processUserInput(&gm, Start);
  EXPECT_EQ(gm.getState(), STATE_MOVING);
  gm.setState(STATE_PAUSE);
  processUserInput(&gm, Pause);
  EXPECT_EQ(gm.getState(), STATE_MOVING);
}

TEST(GameModel_Test, MovingSnake_GameOverOnWallHit) {
  GameModel* gm = getGameModel();
  gm->setState(STATE_MOVING);

  Snake s;
  s.setBody({{0, 0}});
  s.setDirection(Left);
  gm->setSnake(s);

  gm->movingSnake();

  EXPECT_EQ(gm->getState(), STATE_GAME_OVER);
  EXPECT_EQ(gm->getGameInfo()->pause, 2);
}

TEST(GameModel_Test, UpdateCurrentStateReflectsGameInfo) {
  GameModel* gm = getGameModel();
  gm->setState(STATE_MOVING);

  gm->getGameInfo()->score = 42;
  gm->getGameInfo()->level = 3;

  GameInfo_t info = updateCurrentState();

  EXPECT_EQ(info.score, 42);
  EXPECT_EQ(info.level, 3);
  EXPECT_EQ(info.field != nullptr, true);
}

extern "C" void userInput(UserAction_t action, bool hold);

TEST(GameModel_Test, UserInput_StartTriggersMovement) {
  GameModel* gm = getGameModel();
  gm->setState(STATE_START);

  userInput(Start, false);

  EXPECT_EQ(gm->getState(), STATE_MOVING);

  bool hasSnake = false;
  bool hasApple = false;

  for (int y = 0; y < FIELD_HEIGHT; ++y) {
    for (int x = 0; x < FIELD_WIDTH; ++x) {
      if (gm->getGameInfo()->field[y][x] == 1)
        hasSnake = true;
      else if (gm->getGameInfo()->field[y][x] == 2)
        hasApple = true;
    }
  }

  EXPECT_TRUE(hasSnake);
  EXPECT_TRUE(hasApple);
}

TEST(GameModel_Test, MovingSnake_IgnoredInPauseState) {
  GameModel* gm = getGameModel();
  gm->setState(STATE_PAUSE);

  Snake s;
  s.setBody({{5, 5}});
  s.setDirection(Left);
  gm->setSnake(s);

  gm->movingSnake();

  EXPECT_EQ(gm->getState(), STATE_PAUSE);
}

TEST(GameModel_Test, MoveHandler_StartCallsMovingSnake) {
  GameModel gm;
  gm.setState(STATE_MOVING);

  Snake s;
  s.setBody({{5, 5}});
  s.setDirection(Right);
  gm.setSnake(s);
  gm.movingHandler(Start);

  auto field = gm.getGameInfo()->field;
  EXPECT_EQ(field[5][6], 1);
}

TEST(GameModel_Test, MovingSnake_DrawsSnakeAndAppleIfNoCollision) {
  GameModel gm;
  gm.setState(STATE_MOVING);

  Snake s;
  s.setBody({{5, 5}});
  s.setDirection(Right);
  s.setApple({6, 5});
  gm.setSnake(s);

  gm.movingSnake();

  auto field = gm.getGameInfo()->field;
  EXPECT_EQ(field[5][6], 1);
  EXPECT_EQ(field[s.getApple().second][s.getApple().first], 1);
}

TEST(GameModel_Test, ChangePosition_DrawsSnakeAndAppleIfNoCollision) {
  GameModel gm;
  gm.setState(STATE_MOVING);

  Snake s;
  s.setBody({{5, 5}});
  s.setDirection(Right);
  s.setApple({6, 5});
  gm.setSnake(s);

  gm.changePosition();

  auto field = gm.getGameInfo()->field;
  EXPECT_EQ(field[5][6], 1);
  EXPECT_EQ(field[s.getApple().second][s.getApple().first], 1);
}

TEST(GameModel_Test, MoveHandler_LeftIgnoredWhenOppositeDirection) {
  GameModel gm;
  Snake s;
  s.setDirection(Right);
  gm.setSnake(s);
  gm.movingHandler(Left);
  EXPECT_EQ(gm.getSnake().getDirection(), Right);
}

TEST(GameModel_Test, MoveHandler_RightIgnoredWhenOppositeDirection) {
  GameModel gm;
  Snake s;
  s.setDirection(Left);
  gm.setSnake(s);
  gm.movingHandler(Right);
  EXPECT_EQ(gm.getSnake().getDirection(), Left);
}

TEST(GameModel_Test, MoveHandler_UpIgnoredWhenNotTurned) {
  GameModel gm;
  Snake s;
  s.setDirection(Left);
  s.setTurn(0);
  gm.setSnake(s);
  gm.movingHandler(Up);
  EXPECT_EQ(gm.getSnake().getDirection(), Left);
}

TEST(GameModel_Test, MoveHandler_DownIgnoredWhenNotTurned) {
  GameModel gm;
  Snake s;
  s.setDirection(Left);
  s.setTurn(0);
  gm.setSnake(s);
  gm.movingHandler(Down);
  EXPECT_EQ(gm.getSnake().getDirection(), Left);
}

TEST(GameModel_Test, MoveHandler_UpChangesDirectionWhenTurned) {
  GameModel gm;
  Snake s;
  s.setDirection(Left);
  s.setTurn(1);
  gm.setSnake(s);
  gm.movingHandler(Up);
  EXPECT_EQ(gm.getSnake().getDirection(), Up);
}

TEST(GameModel_Test, MoveHandler_DownChangesDirectionWhenTurned) {
  GameModel gm;
  Snake s;
  s.setDirection(Left);
  s.setTurn(1);
  gm.setSnake(s);
  gm.movingHandler(Down);
  EXPECT_EQ(gm.getSnake().getDirection(), Down);
}

TEST(GameModel_Test, MoveHandler_LeftChangesDirection) {
  GameModel gm;
  Snake s;
  s.setDirection(Up);
  gm.setSnake(s);
  gm.movingHandler(Left);
  EXPECT_EQ(gm.getSnake().getDirection(), Left);
}

TEST(GameModel_Test, MoveHandler_RightChangesDirection) {
  GameModel gm;
  gm.getSnake().setDirection(Up);
  gm.movingHandler(Right);
  EXPECT_EQ(gm.getSnake().getDirection(), Right);
}

TEST(GameModel_Test, SaveHighScoreToFile) {
  int test_score = 12345;
  saveHighScore(test_score);

  std::ifstream file("record_snake.txt");
  ASSERT_TRUE(file.is_open());

  int saved_score = 0;
  file >> saved_score;
  file.close();

  EXPECT_EQ(saved_score, test_score);
}

TEST(GameModel_Test, UpdateCurrentState_ReturnsCorrectInfo) {
  GameModel* gm = getGameModel();
  gm->getGameInfo()->score = 777;
  gm->getGameInfo()->level = 4;
  gm->getGameInfo()->speed = 300;
  gm->getGameInfo()->pause = 1;
  EXPECT_EQ(updateCurrentState().score, 777);
  EXPECT_EQ(updateCurrentState().level, 4);
  EXPECT_EQ(updateCurrentState().speed, 300);
  EXPECT_EQ(updateCurrentState().pause, 1);
  EXPECT_NE(updateCurrentState().field, nullptr);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
