// torpedo.h — способность «Торпедный удар».
// Интерфейс задан Участником 1, реализацию (src/torpedo.cpp) пишет
// Участник 2 в ветке feature/sonar-torpedo.

#ifndef SEABATTLE_TORPEDO_H_
#define SEABATTLE_TORPEDO_H_

#include "board.h"

// Сколько торпед за игру. 0 — способность выключена.
// Участник 2: поставить 1, когда реализация будет готова.
constexpr int kTorpedoUses = 0;

struct TorpedoResult {
  ShotResult result = ShotResult::kMiss;  // kMiss, kHit или kKill.
  Coord cell{-1, -1};                     // Клетка попадания или {-1, -1}.
};

// Запускает торпеду по линии номер line.
// horizontal = true  — по строке line слева направо;
// horizontal = false — по столбцу line сверху вниз.
// Торпеда пролетает над уже обстрелянными клетками и останавливается
// на первой целой клетке корабля (Cell::kShip): стреляет в неё через
// board.Shoot и возвращает результат. Корабль не уничтожается целиком —
// подбивается только одна палуба. Если кораблей на линии нет — kMiss,
// поле не меняется.
TorpedoResult LaunchTorpedo(Board& board, int line, bool horizontal);

#endif  // SEABATTLE_TORPEDO_H_
