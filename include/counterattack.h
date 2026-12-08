// counterattack.h — способность «Контратака».
// Интерфейс задан Участником 1, реализацию (src/counterattack.cpp) пишет
// Участник 3 в ветке feature/smoke-counter.
// Приватные поля можно добавлять, публичные методы не менять.

#ifndef SEABATTLE_COUNTERATTACK_H_
#define SEABATTLE_COUNTERATTACK_H_

#include "board.h"

class Counterattack {
 public:
  // Сколько контратак за игру. 0 — способность выключена.
  // Участник 3: поставить, например, 2, когда реализация будет готова.
  static constexpr int kUses = 0;

  // Начало новой партии.
  void Reset();

  // Вызывается после каждого попадания компьютера по полю игрока
  // (result — kHit или kKill). Возвращает true, если игрок получает
  // ответный выстрел (и тратит одно использование).
  bool OnEnemyShot(ShotResult result);

  int uses_left() const { return uses_left_; }

 private:
  int uses_left_ = kUses;
};

#endif  // SEABATTLE_COUNTERATTACK_H_
