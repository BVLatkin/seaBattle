// board_test.cpp — проверка логики поля без ИИ и окна.
// Ответственный: Участник 1. Работает при любом Board::kSize и kFleet.
// Запуск: ./build/board_test — при успехе печатает "Все тесты поля пройдены".

#include <cassert>
#include <iostream>
#include <random>

#include "board.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8);
#endif
  const int n = Board::kSize;

  // 1. Корабли не могут касаться друг друга, даже углами.
  Board board;
  assert(board.PlaceShip(0, 0, 4, true));       // A1-D1
  assert(!board.PlaceShip(1, 4, 1, true));      // E2 касается углом
  assert(!board.PlaceShip(0, n - 3, 4, true));  // выходит за край
  assert(board.PlaceShip(2, 0, 1, true));       // A3 — можно

  // 2. Выстрелы: мимо, ранил, повтор, убил.
  assert(board.Shoot(5, 5) == ShotResult::kMiss);
  assert(board.Shoot(5, 5) == ShotResult::kAlreadyShot);
  assert(board.Shoot(0, 0) == ShotResult::kHit);
  assert(!board.IsSunkAt(0, 0));
  assert(board.Shoot(0, 1) == ShotResult::kHit);
  assert(board.Shoot(0, 2) == ShotResult::kHit);
  assert(board.Shoot(0, 3) == ShotResult::kKill);
  assert(board.IsSunkAt(0, 0) && board.IsSunkAt(0, 3));
  // Клетки вокруг убитого корабля помечены промахами.
  assert(board.CellAt(1, 4) == Cell::kMiss);
  assert(board.Shoot(1, 4) == ShotResult::kAlreadyShot);
  assert(board.Shoot(-1, 3) == ShotResult::kInvalid);
  assert(board.Shoot(n, 0) == ShotResult::kInvalid);

  // 3. Конец игры.
  assert(!board.AllSunk());
  assert(board.Shoot(2, 0) == ShotResult::kKill);
  assert(board.AllSunk());

  // 4. Случайная расстановка всего флота kFleet.
  int fleet_ships = 0;
  int fleet_decks = 0;
  for (int length : Board::kFleet) {
    ++fleet_ships;
    fleet_decks += length;
  }
  std::mt19937 rng(42);
  for (int i = 0; i < 100; ++i) {
    Board random_board;
    random_board.PlaceRandomly(rng);
    assert(static_cast<int>(random_board.ships().size()) == fleet_ships);
    int decks = 0;
    for (int r = 0; r < n; ++r)
      for (int c = 0; c < n; ++c)
        if (random_board.CellAt(r, c) == Cell::kShip) ++decks;
    assert(decks == fleet_decks);
  }

  assert(Board::CoordToString({0, 0}) == "A1");
  assert(Board::CoordToString({9, 9}) == "J10");

  std::cout << "Все тесты поля пройдены (поле " << n << "×" << n << ", "
            << fleet_ships << " кораблей)" << std::endl;
  return 0;
}
