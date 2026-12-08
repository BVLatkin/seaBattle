// smoke.h — способность «Дымовая завеса». Интерфейс: Богдан, реализация: Эльдар.

#ifndef SEABATTLE_SMOKE_H_
#define SEABATTLE_SMOKE_H_

#include "board.h"

class SmokeScreen {
 public:
  // Число использований; 0 — способность выключена.
  static constexpr int kUses = 0;

  void Reset();

  bool Activate();

  // Что «видит» компьютер вместо настоящего результата под завесой.
  ShotResult Filter(ShotResult real) const;

  void OnEnemyTurnEnd();

  bool active() const { return active_; }
  int uses_left() const { return uses_left_; }

 private:
  int uses_left_ = kUses;
  bool active_ = false;
};

#endif
