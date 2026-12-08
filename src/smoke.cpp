// smoke.cpp — способность «Дымовая завеса». Автор: Эльдар.

#include "smoke.h"

void SmokeScreen::Reset() {
  uses_left_ = kUses;
  active_ = false;
}

bool SmokeScreen::Activate() {
  return false;  // TODO(Эльдар)
}

ShotResult SmokeScreen::Filter(ShotResult real) const {
  return real;  // TODO(Эльдар)
}

void SmokeScreen::OnEnemyTurnEnd() {
  // TODO(Эльдар)
}
