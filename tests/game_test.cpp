// game_test.cpp — тесты правил партии и способностей. Автор: Богдан.

#include <cassert>
#include <iostream>

#include "counterattack.h"
#include "game.h"
#include "smoke.h"
#include "sonar.h"
#include "torpedo.h"

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

void PlayFullGame(unsigned seed) {
  Game game(seed);
  assert(game.phase() == Phase::kSetup);
  assert(!game.PlayerShoot({0, 0}));
  assert(game.ShufflePlayerFleet());
  assert(game.StartBattle());
  assert(!game.ShufflePlayerFleet());

  int next = 0;
  for (int step = 0; step < 100000 && game.phase() != Phase::kGameOver;
       ++step) {
    if (game.phase() == Phase::kComputerTurn) {
      game.ComputerStep();
      continue;
    }
    const Board& enemy = game.enemy_board();
    while (next < Board::kSize * Board::kSize) {
      Cell cell = enemy.CellAt(next / Board::kSize, next % Board::kSize);
      if (cell == Cell::kEmpty || cell == Cell::kShip) break;
      ++next;
    }
    assert(next < Board::kSize * Board::kSize);
    assert(game.PlayerShoot({next / Board::kSize, next % Board::kSize}));
  }
  assert(game.phase() == Phase::kGameOver);
  assert(game.player_won() ? game.enemy_board().AllSunk()
                           : game.player_board().AllSunk());
}

void TestSonar() {
  if (kSonarUses == 0) {
    std::cout << "  сонар: выключен (kSonarUses = 0)\n";
    return;
  }
  Board board;
  assert(board.PlaceShip(0, 0, 3, true));
  assert(board.PlaceShip(4, 4, 1, true));
  assert(SonarScan(board, {0, 0}) == 2);
  assert(SonarScan(board, {1, 1}) == 3);
  assert(SonarScan(board, {4, 4}) == 1);
  assert(SonarScan(board, {7, 7}) == 0);
  board.Shoot(0, 0);
  assert(SonarScan(board, {1, 1}) == 3);

  Game game(1);
  game.StartBattle();
  assert(game.sonar_left() == kSonarUses);
  assert(game.UseSonar({4, 4}));
  assert(game.sonar_left() == kSonarUses - 1);
  assert(game.phase() == Phase::kComputerTurn);
  std::cout << "  сонар: OK\n";
}

void TestTorpedo() {
  if (kTorpedoUses == 0) {
    std::cout << "  торпеда: выключена (kTorpedoUses = 0)\n";
    return;
  }
  Board board;
  assert(board.PlaceShip(3, 5, 2, true));
  assert(board.PlaceShip(6, 2, 3, false));

  TorpedoResult t = LaunchTorpedo(board, 3, true);
  assert(t.result == ShotResult::kHit && t.cell.row == 3 && t.cell.col == 5);
  t = LaunchTorpedo(board, 3, true);
  assert(t.result == ShotResult::kKill && t.cell.col == 6);
  t = LaunchTorpedo(board, 2, false);
  assert(t.result == ShotResult::kHit && t.cell.row == 6 && t.cell.col == 2);
  assert(!board.IsSunkAt(6, 2));
  t = LaunchTorpedo(board, 0, true);
  assert(t.result == ShotResult::kMiss && t.cell.row == -1);
  std::cout << "  торпеда: OK\n";
}

void TestSmoke() {
  if (SmokeScreen::kUses == 0) {
    std::cout << "  дымовая завеса: выключена (kUses = 0)\n";
    return;
  }
  SmokeScreen smoke;
  smoke.Reset();
  assert(!smoke.active());
  assert(smoke.Activate());
  assert(smoke.active());
  assert(smoke.uses_left() == SmokeScreen::kUses - 1);
  assert(smoke.Filter(ShotResult::kHit) == ShotResult::kMiss);
  assert(smoke.Filter(ShotResult::kKill) == ShotResult::kMiss);
  assert(smoke.Filter(ShotResult::kMiss) == ShotResult::kMiss);
  smoke.OnEnemyTurnEnd();
  assert(!smoke.active());
  for (int i = 1; i < SmokeScreen::kUses; ++i) {
    assert(smoke.Activate());
    smoke.OnEnemyTurnEnd();
  }
  assert(!smoke.Activate());
  std::cout << "  дымовая завеса: OK\n";
}

void TestCounterattack() {
  if (Counterattack::kUses == 0) {
    std::cout << "  контратака: выключена (kUses = 0)\n";
    return;
  }
  Counterattack counter;
  counter.Reset();
  assert(!counter.OnEnemyShot(ShotResult::kHit));
  for (int i = 0; i < Counterattack::kUses; ++i) {
    assert(counter.OnEnemyShot(ShotResult::kKill));
  }
  assert(counter.uses_left() == 0);
  assert(!counter.OnEnemyShot(ShotResult::kKill));
  std::cout << "  контратака: OK\n";
}

}

int main() {
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);
#endif
  for (unsigned seed = 1; seed <= 30; ++seed) PlayFullGame(seed);
  std::cout << "  30 полных партий: OK\n";
  TestSonar();
  TestTorpedo();
  TestSmoke();
  TestCounterattack();
  std::cout << "Все тесты игры пройдены" << std::endl;
  return 0;
}
