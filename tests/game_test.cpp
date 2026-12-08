// game_test.cpp — проверка правил партии и способностей без окна.
// Ответственный: Участник 1. Проверки способности включаются сами,
// как только её автор поставит число использований больше 0.
// Запуск: ./build/game_test — при успехе печатает "Все тесты игры пройдены".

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

// Играет партию до конца: игрок стреляет по клеткам подряд.
void PlayFullGame(unsigned seed) {
  Game game(seed);
  assert(game.phase() == Phase::kSetup);
  assert(!game.PlayerShoot({0, 0}));  // До начала боя стрелять нельзя.
  assert(game.ShufflePlayerFleet());
  assert(game.StartBattle());
  assert(!game.ShufflePlayerFleet());  // В бою перемешать нельзя.

  int next = 0;
  for (int step = 0; step < 100000 && game.phase() != Phase::kGameOver;
       ++step) {
    if (game.phase() == Phase::kComputerTurn) {
      game.ComputerStep();
      continue;
    }
    // Ход игрока или контратака: ищем ещё не обстрелянную клетку.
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
  assert(board.PlaceShip(0, 0, 3, true));  // A1-C1
  assert(board.PlaceShip(4, 4, 1, true));  // E5
  assert(SonarScan(board, {0, 0}) == 2);   // Угол: A1, B1.
  assert(SonarScan(board, {1, 1}) == 3);   // A1, B1, C1.
  assert(SonarScan(board, {4, 4}) == 1);
  assert(SonarScan(board, {7, 7}) == 0);
  board.Shoot(0, 0);                       // Подбитые тоже считаются.
  assert(SonarScan(board, {1, 1}) == 3);

  Game game(1);
  game.StartBattle();
  assert(game.sonar_left() == kSonarUses);
  assert(game.UseSonar({4, 4}));
  assert(game.sonar_left() == kSonarUses - 1);
  assert(game.phase() == Phase::kComputerTurn);  // Сонар тратит ход.
  std::cout << "  сонар: OK\n";
}

void TestTorpedo() {
  if (kTorpedoUses == 0) {
    std::cout << "  торпеда: выключена (kTorpedoUses = 0)\n";
    return;
  }
  Board board;
  assert(board.PlaceShip(3, 5, 2, true));  // F4-G4
  assert(board.PlaceShip(6, 2, 3, false));  // C7-C9

  TorpedoResult t = LaunchTorpedo(board, 3, true);  // По строке 4.
  assert(t.result == ShotResult::kHit && t.cell.row == 3 && t.cell.col == 5);
  t = LaunchTorpedo(board, 3, true);  // Пролетает над F4, бьёт G4.
  assert(t.result == ShotResult::kKill && t.cell.col == 6);
  t = LaunchTorpedo(board, 2, false);  // По столбцу C — сверху вниз.
  assert(t.result == ShotResult::kHit && t.cell.row == 6 && t.cell.col == 2);
  assert(!board.IsSunkAt(6, 2));  // Корабль не уничтожен целиком.
  t = LaunchTorpedo(board, 0, true);  // Пустая строка.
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
  assert(!smoke.Activate());  // Использования закончились.
  std::cout << "  дымовая завеса: OK\n";
}

void TestCounterattack() {
  if (Counterattack::kUses == 0) {
    std::cout << "  контратака: выключена (kUses = 0)\n";
    return;
  }
  Counterattack counter;
  counter.Reset();
  assert(!counter.OnEnemyShot(ShotResult::kHit));  // Только за убитый.
  for (int i = 0; i < Counterattack::kUses; ++i) {
    assert(counter.OnEnemyShot(ShotResult::kKill));
  }
  assert(counter.uses_left() == 0);
  assert(!counter.OnEnemyShot(ShotResult::kKill));
  std::cout << "  контратака: OK\n";
}

}  // namespace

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
