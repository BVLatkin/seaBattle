// torpedo.h — способность «Торпедный удар». Интерфейс: Богдан, реализация: Дима.

#ifndef SEABATTLE_TORPEDO_H_
#define SEABATTLE_TORPEDO_H_

#include "board.h"

// Число использований
static constexpr int kTorpedoUses = 1;

struct TorpedoResult {
  ShotResult result = ShotResult::kMiss;
  Coord cell{-1, -1};
};

// Торпеда по строке (horizontal) или столбцу: подбивает первую целую палубу.
TorpedoResult LaunchTorpedo(Board& board, int line, bool horizontal);

#endif
