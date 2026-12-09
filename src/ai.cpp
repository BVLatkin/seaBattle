
#include "ai.h"

Ai::Ai(unsigned seed) : rng_(seed) {}

bool Ai::IsShot(Coord coord) const {
  return shots_[coord.row][coord.col];
}

void Ai::AddTarget(Coord coord) {
  if (!Board::InBounds(coord.row, coord.col)) return;
  if (IsShot(coord)) return;
  if (excluded_[coord.row][coord.col]) return;

  for (const Coord& target : targets_) {
    if (target.row == coord.row && target.col == coord.col) {
      return;
    }
  }

  targets_.push_back(coord);
}

Coord Ai::NextShot() {
  while (!targets_.empty()) {
    Coord target = targets_.back();
    targets_.pop_back();

    if (!IsShot(target) && !excluded_[target.row][target.col]) {
      return target;
    }
  }

  std::vector<Coord> available;

  // Сначала выбираем клетки, которые не исключены.
  for (int row = 0; row < Board::kSize; ++row) {
    for (int col = 0; col < Board::kSize; ++col) {
      if (!shots_[row][col] && !excluded_[row][col]) {
        available.push_back({row, col});
      }
    }
  }

  // Если такие клетки закончились, берём любые необстрелянные.
  if (available.empty()) {
    for (int row = 0; row < Board::kSize; ++row) {
      for (int col = 0; col < Board::kSize; ++col) {
        if (!shots_[row][col]) {
          available.push_back({row, col});
        }
      }
    }
  }

  if (available.empty()) {
    return {0, 0};
  }

  std::uniform_int_distribution<int> dist(
      0, static_cast<int>(available.size()) - 1);

  return available[dist(rng_)];
}

void Ai::ReportResult(Coord shot, ShotResult result) {
  if (!Board::InBounds(shot.row, shot.col)) return;

  shots_[shot.row][shot.col] = true;

  if (result == ShotResult::kHit) {
    hits_.push_back(shot);

    if (hits_.size() == 1) {
      AddTarget({shot.row - 1, shot.col});
      AddTarget({shot.row + 1, shot.col});
      AddTarget({shot.row, shot.col - 1});
      AddTarget({shot.row, shot.col + 1});
    } else {
      targets_.clear();

      bool horizontal = hits_[0].row == shot.row;

      if (horizontal) {
        AddTarget({shot.row, shot.col - 1});
        AddTarget({shot.row, shot.col + 1});
      } else {
        AddTarget({shot.row - 1, shot.col});
        AddTarget({shot.row + 1, shot.col});
      }
    }
  }

  if (result == ShotResult::kKill) {
    for (const Coord& hit : hits_) {
      for (int row = hit.row - 1; row <= hit.row + 1; ++row) {
        for (int col = hit.col - 1; col <= hit.col + 1; ++col) {
          if (Board::InBounds(row, col)) {
            excluded_[row][col] = true;
          }
        }
      }
    }

    for (int row = shot.row - 1; row <= shot.row + 1; ++row) {
      for (int col = shot.col - 1; col <= shot.col + 1; ++col) {
        if (Board::InBounds(row, col)) {
          excluded_[row][col] = true;
        }
      }
    }

    hits_.clear();
    targets_.clear();
  }
}
