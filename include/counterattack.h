// counterattack.h — способность «Контратака». Интерфейс: Богдан, реализация: Дима.

#ifndef SEABATTLE_COUNTERATTACK_H_
#define SEABATTLE_COUNTERATTACK_H_

#include "board.h"

class Counterattack {
 public:
  // Число использований; 0 — способность выключена.
  static constexpr int kUses = 0;

  void Reset();

  // true — игрок получает ответный выстрел.
  bool OnEnemyShot(ShotResult result);

  int uses_left() const { return uses_left_; }

 private:
  int uses_left_ = kUses;
};

#endif
