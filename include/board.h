// board.h — поле, корабли и выстрелы. Автор: Богдан.

#ifndef SEABATTLE_BOARD_H_
#define SEABATTLE_BOARD_H_

#include <random>
#include <string>
#include <vector>

struct Coord {
  int row;
  int col;
};

struct Ship {
  int row;
  int col;
  int length;
  bool horizontal;
  int hits = 0;

  bool IsSunk() const { return hits >= length; }
};

enum class Cell { kEmpty, kShip, kMiss, kHit };

enum class ShotResult { kMiss, kHit, kKill, kAlreadyShot, kInvalid };

class Board {
 public:
  // Размер поля и состав флота (поле 12×12 делает Дима).
  static constexpr int kSize = 10;

  static constexpr int kFleet[] = {4, 3, 3, 2, 2, 2, 1, 1, 1, 1};

  Board();

  void Clear();

  bool CanPlace(int row, int col, int length, bool horizontal) const;

  bool PlaceShip(int row, int col, int length, bool horizontal);

  void PlaceRandomly(std::mt19937& rng);

  ShotResult Shoot(int row, int col);

  bool AllSunk() const;

  int AliveShips() const;

  bool IsSunkAt(int row, int col) const;

  Cell CellAt(int row, int col) const { return cells_[row][col]; }
  const std::vector<Ship>& ships() const { return ships_; }

  static bool InBounds(int row, int col);

  static std::string CoordToString(Coord coord);

 private:
  void MarkAroundShip(const Ship& ship);

  Cell cells_[kSize][kSize];
  int ship_index_[kSize][kSize];
  std::vector<Ship> ships_;
};

#endif
