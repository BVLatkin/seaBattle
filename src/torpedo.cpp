// torpedo.cpp — способность «Торпедный удар».
// Ответственный: Участник 3 (ветка feature/torpedo-counter).

#include "torpedo.h"

TorpedoResult LaunchTorpedo(Board& board, int line, bool horizontal) {
  // horizontal == true  → идём по строке line слева направо
  // horizontal == false → идём по столбцу line сверху вниз
  for (int i = 0; i < Board::kSize; ++i) {
    int row = horizontal ? line : i;
    int col = horizontal ? i : line;

    if (board.CellAt(row, col) != Cell::kShip) {
      continue;  // промахи, подбитые палубы, пусто — пролетаем
    }

    // Нашли первую целую палубу — стреляем.
    ShotResult result = board.Shoot(row, col);
    return TorpedoResult{result, Coord{row, col}};
  }

  // Целых палуб на линии нет.
  return TorpedoResult{};
}
