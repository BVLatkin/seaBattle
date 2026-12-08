// sonar.h — способность «Сонар».
// Интерфейс задан Участником 1, реализацию (src/sonar.cpp) пишет
// Участник 2 в ветке feature/sonar-torpedo.

#ifndef SEABATTLE_SONAR_H_
#define SEABATTLE_SONAR_H_

#include "board.h"

// Сколько раз за игру можно использовать сонар.
// 0 — способность выключена (кнопка в окне неактивна).
// Участник 2: поставить 3, когда реализация будет готова.
constexpr int kSonarUses = 0;

// Сканирует квадрат 3×3 с центром в клетке center на поле board.
// Возвращает, сколько в этом квадрате клеток с кораблями — и целых
// (Cell::kShip), и подбитых (Cell::kHit). Клетки за краем поля
// не считаются. Поле не изменяется.
int SonarScan(const Board& board, Coord center);

#endif  // SEABATTLE_SONAR_H_
