
#include "smoke.h"

void SmokeScreen::Reset() {
  uses_left_ = kUses;
  active_ = false;
}

bool SmokeScreen::Activate() {
  if (active_ || uses_left_ == 0) {
    return false;
  }

  --uses_left_;
  active_ = true;
  return true;
}

ShotResult SmokeScreen::Filter(ShotResult real) const {
  if (active_) {
    return ShotResult::kMiss;
  }

  return real;
}

void SmokeScreen::OnEnemyTurnEnd() {
  active_ = false;
}
