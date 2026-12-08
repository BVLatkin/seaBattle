// counterattack.cpp — способность «Контратака». Автор: Дима.

#include "counterattack.h"

void Counterattack::Reset() { uses_left_ = kUses; }

bool Counterattack::OnEnemyShot(ShotResult result) {
  (void)result;
  return false;  // TODO(Дима)
}
