// sonar.h — способность «Сонар». Интерфейс: Богдан, реализация: Эльдар.

#ifndef SEABATTLE_SONAR_H_
#define SEABATTLE_SONAR_H_

#include "board.h"

// Число использований; 0 — способность выключена.
constexpr int kSonarUses = 3;

// Сколько клеток с кораблями (kShip и kHit) в квадрате 3×3 вокруг center.
int SonarScan(const Board& board, Coord center);

#endif
