// smoke.cpp — способность «Дымовая завеса».
// ЗАГЛУШКА от Участника 1. Участник 3 заменяет тела методов.

#include "smoke.h"

void SmokeScreen::Reset() {
  uses_left_ = kUses;
  active_ = false;
}

bool SmokeScreen::Activate() {
  return false;  // TODO(Участник 3): поставить завесу, потратить использование.
}

ShotResult SmokeScreen::Filter(ShotResult real) const {
  return real;  // TODO(Участник 3): скрыть результат от компьютера.
}

void SmokeScreen::OnEnemyTurnEnd() {
  // TODO(Участник 3): завеса рассеивается.
}
