// sonar.cpp — способность «Сонар». Автор: Эльдар.

#include "sonar.h"

int SonarScan(const Board& board, Coord center) {
  int count = 0;

  for (int row = center.row - 1; row <= center.row + 1; ++row) {
    for (int col = center.col - 1; col <= center.col + 1; ++col) {
      if (!Board::InBounds(row, col)) {
        continue;
      }

      Cell cell = board.CellAt(row, col);

      if (cell == Cell::kShip || cell == Cell::kHit) {
        ++count;
      }
    }
  }

  return count;
}