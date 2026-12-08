// counterattack.cpp — способность «Контратака».
// ЗАГЛУШКА от Участника 1. Участник 3 заменяет тела методов.

#include "counterattack.h"

void Counterattack::Reset() { uses_left_ = kUses; }

bool Counterattack::OnEnemyShot(ShotResult result) {
  (void)result;
  return false;  // TODO(Участник 3): ответный выстрел, когда убит корабль.
}
