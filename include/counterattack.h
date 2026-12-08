// counterattack.h — способность «Контратака».

#ifndef SEABATTLE_COUNTERATTACK_H_
#define SEABATTLE_COUNTERATTACK_H_

#include "board.h"

static constexpr int kUses = 2;

class Counterattack {
 public:
  void Reset();
  bool OnEnemyShot(ShotResult result);
  int uses_left() const { return uses_left_; }

 private:
  int uses_left_ = kUses;
};

#endif