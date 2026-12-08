// smoke.h — способность «Дымовая завеса».
// Интерфейс задан Участником 1, реализацию (src/smoke.cpp) пишет
// Участник 3 в ветке feature/smoke-counter.
// Приватные поля можно добавлять, публичные методы не менять —
// их вызывает Game.

#ifndef SEABATTLE_SMOKE_H_
#define SEABATTLE_SMOKE_H_

#include "board.h"

class SmokeScreen {
 public:
  // Сколько раз за игру можно поставить завесу. 0 — способность выключена.
  // Участник 3: поставить 1, когда реализация будет готова.
  static constexpr int kUses = 0;

  // Начало новой партии: вернуть все использования, снять завесу.
  void Reset();

  // Пытается поставить завесу. false — если использований не осталось
  // или завеса уже стоит.
  bool Activate();

  // Что «увидит» компьютер вместо настоящего результата своего выстрела,
  // пока завеса стоит. Вызывается только при активной завесе.
  ShotResult Filter(ShotResult real) const;

  // Ход компьютера закончился — завеса рассеивается.
  void OnEnemyTurnEnd();

  bool active() const { return active_; }
  int uses_left() const { return uses_left_; }

 private:
  int uses_left_ = kUses;
  bool active_ = false;
};

#endif  // SEABATTLE_SMOKE_H_
