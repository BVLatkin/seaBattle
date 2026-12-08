// game.cpp — правила партии.
// Ответственный: Участник 1 (ветка feature/gui).

#include "game.h"

#include <exception>

#include "sonar.h"
#include "torpedo.h"

namespace {

std::string ResultText(ShotResult result) {
  switch (result) {
    case ShotResult::kMiss:
      return "мимо";
    case ShotResult::kHit:
      return "ранил";
    case ShotResult::kKill:
      return "убил!";
    default:
      return "—";
  }
}

bool IsHit(ShotResult result) {
  return result == ShotResult::kHit || result == ShotResult::kKill;
}

std::string LineName(int line, bool horizontal) {
  if (horizontal) return "строке " + std::to_string(line + 1);
  return "столбцу " + std::string(1, static_cast<char>('A' + line));
}

}  // namespace

Game::Game(unsigned seed) : rng_(seed) { NewGame(); }

void Game::NewGame() {
  player_board_.PlaceRandomly(rng_);
  enemy_board_.PlaceRandomly(rng_);
  ai_ = std::make_unique<Ai>(static_cast<unsigned>(rng_()));
  smoke_.Reset();
  counterattack_.Reset();
  sonar_left_ = kSonarUses;
  torpedo_left_ = kTorpedoUses;
  sonar_readings_.clear();
  log_.clear();
  last_computer_shot_ = {-1, -1};
  player_won_ = false;
  phase_ = Phase::kSetup;
  Log("Расставьте флот: «Перемешать» или «В бой!».");
}

bool Game::ShufflePlayerFleet() {
  if (phase_ != Phase::kSetup) return false;
  player_board_.PlaceRandomly(rng_);
  return true;
}

bool Game::StartBattle() {
  if (phase_ != Phase::kSetup) return false;
  phase_ = Phase::kPlayerTurn;
  Log("Бой начался! Ваш ход.");
  return true;
}

bool Game::PlayerShoot(Coord target) {
  if (phase_ != Phase::kPlayerTurn && phase_ != Phase::kCounterattack) {
    return false;
  }
  ShotResult result = enemy_board_.Shoot(target.row, target.col);
  if (!IsHit(result) && result != ShotResult::kMiss) return false;

  std::string who = phase_ == Phase::kCounterattack ? "Контратака" : "Вы";
  Log(who + " → " + Board::CoordToString(target) + ": " + ResultText(result));
  AfterPlayerShot(result);
  return true;
}

bool Game::UseSonar(Coord center) {
  if (!IsPlayerTurn() || sonar_left_ <= 0) return false;
  if (!Board::InBounds(center.row, center.col)) return false;

  int ships = SonarScan(enemy_board_, center);
  --sonar_left_;
  sonar_readings_.push_back({center, ships});
  Log("Сонар в районе " + Board::CoordToString(center) +
      ": клеток с кораблями — " + std::to_string(ships));
  phase_ = Phase::kComputerTurn;  // Сканирование тратит ход.
  return true;
}

bool Game::UseTorpedo(int line, bool horizontal) {
  if (!IsPlayerTurn() || torpedo_left_ <= 0) return false;
  if (line < 0 || line >= Board::kSize) return false;

  TorpedoResult torpedo = LaunchTorpedo(enemy_board_, line, horizontal);
  --torpedo_left_;
  if (IsHit(torpedo.result)) {
    Log("Торпеда по " + LineName(line, horizontal) + " → " +
        Board::CoordToString(torpedo.cell) + ": " +
        ResultText(torpedo.result));
    AfterPlayerShot(torpedo.result);
  } else {
    Log("Торпеда прошла по " + LineName(line, horizontal) +
        " и ни в кого не попала.");
    AfterPlayerShot(ShotResult::kMiss);
  }
  return true;
}

bool Game::UseSmoke() {
  if (!IsPlayerTurn() || !smoke_.Activate()) return false;
  Log("Дымовая завеса! Компьютер не узнает результаты следующего хода.");
  return true;
}

void Game::AfterPlayerShot(ShotResult result) {
  if (enemy_board_.AllSunk()) {
    phase_ = Phase::kGameOver;
    player_won_ = true;
    Log("ПОБЕДА! Флот противника уничтожен.");
    return;
  }
  if (phase_ == Phase::kCounterattack) {
    phase_ = Phase::kComputerTurn;  // Компьютер продолжает свой ход.
    return;
  }
  if (result == ShotResult::kMiss) phase_ = Phase::kComputerTurn;
}

void Game::ComputerStep() {
  if (phase_ != Phase::kComputerTurn) return;

  // Защита от зацикливания, если ИИ выдаёт уже обстрелянные клетки.
  const int kMaxAttempts = 500;
  for (int attempt = 0; attempt < kMaxAttempts; ++attempt) {
    Coord shot = AskAi();
    ShotResult real = player_board_.Shoot(shot.row, shot.col);
    if (!IsHit(real) && real != ShotResult::kMiss) {
      ai_->ReportResult(shot, real);
      continue;
    }
    ResolveComputerShot(shot, real);
    return;
  }
  // ИИ застрял — стреляем по случайной свободной клетке, чтобы игра шла.
  Coord shot = RandomOpenCell();
  ResolveComputerShot(shot, player_board_.Shoot(shot.row, shot.col));
}

// Спрашивает у ИИ клетку. Если ИИ выбросил исключение (например, решил,
// что клеток не осталось), игра не падает, а берёт случайную свободную.
Coord Game::AskAi() {
  try {
    return ai_->NextShot();
  } catch (const std::exception&) {
    return RandomOpenCell();
  }
}

Coord Game::RandomOpenCell() {
  std::vector<Coord> open;
  for (int r = 0; r < Board::kSize; ++r) {
    for (int c = 0; c < Board::kSize; ++c) {
      Cell cell = player_board_.CellAt(r, c);
      if (cell == Cell::kEmpty || cell == Cell::kShip) open.push_back({r, c});
    }
  }
  if (open.empty()) return {0, 0};
  std::uniform_int_distribution<size_t> pick(0, open.size() - 1);
  return open[pick(rng_)];
}

void Game::ResolveComputerShot(Coord shot, ShotResult real) {
  // Под дымовой завесой компьютер получает искажённый результат.
  ShotResult seen = smoke_.active() ? smoke_.Filter(real) : real;
  ai_->ReportResult(shot, seen);
  last_computer_shot_ = shot;

  std::string line = "Компьютер → " + Board::CoordToString(shot) + ": " +
                     ResultText(real);
  if (seen != real) line += " (скрыто дымом)";
  Log(line);

  if (player_board_.AllSunk()) {
    phase_ = Phase::kGameOver;
    player_won_ = false;
    Log("ПОРАЖЕНИЕ. Компьютер потопил весь ваш флот.");
    return;
  }
  if (real == ShotResult::kMiss) {
    EndComputerTurn();
  } else if (counterattack_.OnEnemyShot(real)) {
    phase_ = Phase::kCounterattack;
    Log("КОНТРАТАКА! У вас один ответный выстрел.");
  }
}

void Game::EndComputerTurn() {
  smoke_.OnEnemyTurnEnd();
  phase_ = Phase::kPlayerTurn;
}

void Game::Log(const std::string& line) {
  log_.push_back(line);
  const size_t kMaxLines = 100;
  if (log_.size() > kMaxLines) log_.erase(log_.begin());
}
