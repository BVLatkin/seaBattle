// counterattack.cpp — контратака после потери своего корабля.

#include "counterattack.h"

void Counterattack::Reset() {
  uses_left_ = kUses;
}

bool Counterattack::OnEnemyShot(ShotResult result) {
  if (result == ShotResult::kKill && uses_left_ > 0) {
    --uses_left_;
    return true;
  }
  return false;
}