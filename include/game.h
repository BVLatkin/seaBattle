// game.h — правила партии: ходы, способности, победа. Автор: Богдан.

#ifndef SEABATTLE_GAME_H_
#define SEABATTLE_GAME_H_

#include <memory>
#include <random>
#include <string>
#include <vector>

#include "ai.h"
#include "board.h"
#include "counterattack.h"
#include "smoke.h"

enum class Phase {
  kSetup,
  kPlayerTurn,
  kComputerTurn,
  kCounterattack,
  kGameOver,
};

struct SonarReading {
  Coord center;
  int ships;
};

class Game {
 public:
  explicit Game(unsigned seed);

  void NewGame();

  bool ShufflePlayerFleet();

  bool StartBattle();

  bool PlayerShoot(Coord target);
  bool UseSonar(Coord center);
  bool UseTorpedo(int line, bool horizontal);
  bool UseSmoke();

  void ComputerStep();

  Phase phase() const { return phase_; }
  bool player_won() const { return player_won_; }
  const Board& player_board() const { return player_board_; }
  const Board& enemy_board() const { return enemy_board_; }
  const std::vector<std::string>& log() const { return log_; }
  const std::vector<SonarReading>& sonar_readings() const {
    return sonar_readings_;
  }
  Coord last_computer_shot() const { return last_computer_shot_; }

  int sonar_left() const { return sonar_left_; }
  int torpedo_left() const { return torpedo_left_; }
  int smoke_left() const { return smoke_.uses_left(); }
  bool smoke_active() const { return smoke_.active(); }
  int counterattacks_left() const { return counterattack_.uses_left(); }

 private:
  bool IsPlayerTurn() const { return phase_ == Phase::kPlayerTurn; }
  void AfterPlayerShot(ShotResult result);
  Coord AskAi();
  Coord RandomOpenCell();
  void ResolveComputerShot(Coord shot, ShotResult real);
  void EndComputerTurn();
  void Log(const std::string& line);

  std::mt19937 rng_;
  Board player_board_;
  Board enemy_board_;
  std::unique_ptr<Ai> ai_;
  SmokeScreen smoke_;
  Counterattack counterattack_;

  Phase phase_ = Phase::kSetup;
  bool player_won_ = false;
  int sonar_left_ = 0;
  int torpedo_left_ = 0;
  std::vector<SonarReading> sonar_readings_;
  std::vector<std::string> log_;
  Coord last_computer_shot_{-1, -1};
};

#endif
