// gui.cpp — окно игры на библиотеке raylib.
// Ответственный: Участник 1 (ветка feature/gui).
//
// Слева — ваш флот, справа — поле противника. Ход — щелчок мышью по полю
// противника. Внизу кнопки способностей и журнал боя. Поле рисуется заново
// каждый кадр на одном и том же месте, поэтому ничего не «прокручивается».

#include "gui.h"

#include <string>
#include <vector>

#include "raylib.h"

namespace {

// --- Размеры и расположение -------------------------------------------------

constexpr int kWindowWidth = 1100;
constexpr int kWindowHeight = 820;
constexpr int kCell = 400 / Board::kSize;  // Подстраивается под размер поля.
constexpr int kGrid = kCell * Board::kSize;
constexpr int kPlayerX = 80;
constexpr int kEnemyX = 620;
constexpr int kBoardY = 150;
constexpr float kComputerDelay = 0.6f;  // Пауза между выстрелами компьютера.

// --- Цвета ------------------------------------------------------------------

constexpr Color kBackground{12, 28, 48, 255};
constexpr Color kWater{24, 66, 110, 255};
constexpr Color kWaterHover{58, 118, 178, 255};
constexpr Color kGridLine{44, 92, 140, 255};
constexpr Color kShipColor{150, 162, 178, 255};
constexpr Color kHitColor{232, 70, 56, 255};
constexpr Color kSunkColor{96, 30, 30, 255};
constexpr Color kMissColor{190, 212, 232, 255};
constexpr Color kText{232, 240, 248, 255};
constexpr Color kTextDim{130, 158, 186, 255};
constexpr Color kAccent{255, 196, 0, 255};
constexpr Color kWin{110, 220, 120, 255};
constexpr Color kButton{36, 92, 146, 255};
constexpr Color kButtonHover{58, 124, 186, 255};
constexpr Color kButtonActive{196, 136, 0, 255};
constexpr Color kButtonDisabled{34, 48, 66, 255};
constexpr Color kSmoke{170, 178, 188, 255};
constexpr Color kDark{12, 20, 32, 255};

// Что делает щелчок по полю противника.
enum class Mode { kShoot, kSonar, kTorpedoRow, kTorpedoColumn };

enum class Action {
  kShuffle,
  kStart,
  kSonar,
  kTorpedoRow,
  kTorpedoColumn,
  kSmoke,
  kNewGame,
};

struct Button {
  Action action;
  Rectangle rect;
  std::string label;
  bool enabled;
  bool active;
};

class GameWindow {
 public:
  explicit GameWindow(Game& game) : game_(game) {}
  void Run();

 private:
  // Ввод и логика кадра.
  void HandleInput();
  void DoAction(Action action);
  void ClickEnemyCell(Coord cell);
  void UpdateComputer(float dt);
  std::vector<Button> MakeButtons() const;
  bool HoveredEnemyCell(Coord* cell) const;
  bool CanTarget() const;
  bool InHighlight(Coord hover, int row, int col) const;

  // Рисование.
  void LoadUiFont();
  void Draw();
  void DrawBoard(const Board& board, int x, bool is_enemy);
  void DrawLabels(int x);
  void DrawSonarReadings();
  void DrawStatus();
  void DrawButtons();
  void DrawLog();
  void Text(const std::string& text, float x, float y, float size,
            Color color);
  void TextCentered(const std::string& text, float center_x, float y,
                    float size, Color color);
  float TextWidth(const std::string& text, float size);

  Game& game_;
  Font font_{};
  bool own_font_ = false;
  Mode mode_ = Mode::kShoot;
  float computer_timer_ = 0.0f;
};

// --- Цикл окна --------------------------------------------------------------

void GameWindow::Run() {
  SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
  InitWindow(kWindowWidth, kWindowHeight, "Морской бой");
  SetTargetFPS(60);
  LoadUiFont();

  while (!WindowShouldClose()) {
    HandleInput();
    UpdateComputer(GetFrameTime());
    BeginDrawing();
    Draw();
    EndDrawing();
  }

  if (own_font_) UnloadFont(font_);
  CloseWindow();
}

// Шрифт с кириллицей: сначала из папки assets проекта, потом системные.
void GameWindow::LoadUiFont() {
  std::vector<int> codepoints;
  for (int c = 32; c < 127; ++c) codepoints.push_back(c);
  for (int c = 0x410; c <= 0x44F; ++c) codepoints.push_back(c);  // А..я
  for (int c : {0x401, 0x451, 0x2014, 0x2026, 0x2192, 0x2193, 0x00AB,
                0x00BB, 0x00D7}) {
    codepoints.push_back(c);  // Ё ё — … → ↓ « » ×
  }

  const std::string app_dir = GetApplicationDirectory();
  const std::vector<std::string> candidates = {
      "assets/DejaVuSans.ttf",
      app_dir + "assets/DejaVuSans.ttf",
      app_dir + "../assets/DejaVuSans.ttf",
      app_dir + "../../assets/DejaVuSans.ttf",
      "/System/Library/Fonts/Supplemental/Arial.ttf",
      "C:/Windows/Fonts/arial.ttf",
      "/usr/share/fonts/dejavu/DejaVuSans.ttf",
      "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
  };
  for (const std::string& path : candidates) {
    if (!FileExists(path.c_str())) continue;
    font_ = LoadFontEx(path.c_str(), 48, codepoints.data(),
                       static_cast<int>(codepoints.size()));
    if (font_.glyphCount > 0 && font_.texture.id > 0) {
      own_font_ = true;
      SetTextureFilter(font_.texture, TEXTURE_FILTER_BILINEAR);
      return;
    }
  }
  font_ = GetFontDefault();  // Без кириллицы, но окно всё равно откроется.
}

// --- Ввод -------------------------------------------------------------------

void GameWindow::HandleInput() {
  if (!CanTarget() || game_.phase() == Phase::kCounterattack) {
    mode_ = Mode::kShoot;
  }
  if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) mode_ = Mode::kShoot;

  const Vector2 mouse = GetMousePosition();
  bool pointer = false;

  for (const Button& button : MakeButtons()) {
    if (!button.enabled || !CheckCollisionPointRec(mouse, button.rect)) {
      continue;
    }
    pointer = true;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      DoAction(button.action);
      return;
    }
  }

  Coord cell{};
  if (CanTarget() && HoveredEnemyCell(&cell)) {
    pointer = true;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) ClickEnemyCell(cell);
  }
  SetMouseCursor(pointer ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);
}

void GameWindow::DoAction(Action action) {
  // Повторный щелчок по активной кнопке отменяет режим.
  auto toggle = [this](Mode mode) {
    mode_ = mode_ == mode ? Mode::kShoot : mode;
  };
  switch (action) {
    case Action::kShuffle:
      game_.ShufflePlayerFleet();
      break;
    case Action::kStart:
      game_.StartBattle();
      break;
    case Action::kSonar:
      toggle(Mode::kSonar);
      break;
    case Action::kTorpedoRow:
      toggle(Mode::kTorpedoRow);
      break;
    case Action::kTorpedoColumn:
      toggle(Mode::kTorpedoColumn);
      break;
    case Action::kSmoke:
      game_.UseSmoke();
      break;
    case Action::kNewGame:
      game_.NewGame();
      mode_ = Mode::kShoot;
      computer_timer_ = 0.0f;
      break;
  }
}

void GameWindow::ClickEnemyCell(Coord cell) {
  switch (mode_) {
    case Mode::kShoot:
      game_.PlayerShoot(cell);
      break;
    case Mode::kSonar:
      game_.UseSonar(cell);
      break;
    case Mode::kTorpedoRow:
      game_.UseTorpedo(cell.row, true);
      break;
    case Mode::kTorpedoColumn:
      game_.UseTorpedo(cell.col, false);
      break;
  }
  mode_ = Mode::kShoot;
}

void GameWindow::UpdateComputer(float dt) {
  if (game_.phase() != Phase::kComputerTurn) {
    computer_timer_ = 0.0f;
    return;
  }
  computer_timer_ += dt;
  if (computer_timer_ >= kComputerDelay) {
    computer_timer_ = 0.0f;
    game_.ComputerStep();
  }
}

std::vector<Button> GameWindow::MakeButtons() const {
  std::vector<Button> buttons;
  const float y = 616.0f;
  const float height = 46.0f;
  const Phase phase = game_.phase();

  if (phase == Phase::kSetup) {
    buttons.push_back({Action::kShuffle, {320, y, 220, height},
                       "Перемешать", true, false});
    buttons.push_back({Action::kStart, {560, y, 220, height}, "В бой!",
                       true, false});
    return buttons;
  }
  if (phase == Phase::kGameOver) {
    buttons.push_back({Action::kNewGame, {450, y, 200, height},
                       "Новая игра", true, false});
    return buttons;
  }

  const bool my_turn = phase == Phase::kPlayerTurn;
  const float width = 196.0f;
  const float gap = 12.0f;
  float x = (kWindowWidth - (5 * width + 4 * gap)) / 2.0f;
  auto add = [&](Action action, const std::string& label, bool enabled,
                 bool active) {
    buttons.push_back({action, {x, y, width, height}, label, enabled, active});
    x += width + gap;
  };
  const std::string sonar = std::to_string(game_.sonar_left());
  const std::string torpedo = std::to_string(game_.torpedo_left());
  const std::string smoke = std::to_string(game_.smoke_left());
  add(Action::kSonar, "Сонар (" + sonar + ")",
      my_turn && game_.sonar_left() > 0, mode_ == Mode::kSonar);
  add(Action::kTorpedoRow, "Торпеда → (" + torpedo + ")",
      my_turn && game_.torpedo_left() > 0, mode_ == Mode::kTorpedoRow);
  add(Action::kTorpedoColumn, "Торпеда ↓ (" + torpedo + ")",
      my_turn && game_.torpedo_left() > 0, mode_ == Mode::kTorpedoColumn);
  add(Action::kSmoke, "Дым. завеса (" + smoke + ")",
      my_turn && game_.smoke_left() > 0 && !game_.smoke_active(),
      game_.smoke_active());
  add(Action::kNewGame, "Новая игра", true, false);
  return buttons;
}

bool GameWindow::HoveredEnemyCell(Coord* cell) const {
  const Vector2 mouse = GetMousePosition();
  const int col = static_cast<int>(mouse.x - kEnemyX) / kCell;
  const int row = static_cast<int>(mouse.y - kBoardY) / kCell;
  if (mouse.x < kEnemyX || mouse.y < kBoardY) return false;
  if (!Board::InBounds(row, col)) return false;
  *cell = {row, col};
  return true;
}

bool GameWindow::CanTarget() const {
  return game_.phase() == Phase::kPlayerTurn ||
         game_.phase() == Phase::kCounterattack;
}

// Какие клетки подсвечивать под курсором в текущем режиме.
bool GameWindow::InHighlight(Coord hover, int row, int col) const {
  switch (mode_) {
    case Mode::kShoot:
      return row == hover.row && col == hover.col;
    case Mode::kSonar:
      return row >= hover.row - 1 && row <= hover.row + 1 &&
             col >= hover.col - 1 && col <= hover.col + 1;
    case Mode::kTorpedoRow:
      return row == hover.row;
    case Mode::kTorpedoColumn:
      return col == hover.col;
  }
  return false;
}

// --- Рисование ----------------------------------------------------------------

void GameWindow::Draw() {
  ClearBackground(kBackground);
  TextCentered("МОРСКОЙ БОЙ", kWindowWidth / 2.0f, 20, 38, kAccent);

  const Board& mine = game_.player_board();
  const Board& enemy = game_.enemy_board();
  Text("Ваш флот — на плаву: " + std::to_string(mine.AliveShips()), kPlayerX,
       92, 22, kText);
  Text("Противник — на плаву: " + std::to_string(enemy.AliveShips()), kEnemyX,
       92, 22, kText);

  DrawLabels(kPlayerX);
  DrawLabels(kEnemyX);
  DrawBoard(mine, kPlayerX, false);
  DrawBoard(enemy, kEnemyX, true);
  DrawSonarReadings();

  // Последний выстрел компьютера — жёлтая рамка на вашем поле.
  const Coord last = game_.last_computer_shot();
  if (Board::InBounds(last.row, last.col)) {
    DrawRectangleLinesEx({static_cast<float>(kPlayerX + last.col * kCell),
                          static_cast<float>(kBoardY + last.row * kCell),
                          static_cast<float>(kCell),
                          static_cast<float>(kCell)},
                         3, kAccent);
  }

  if (game_.smoke_active()) {
    const Rectangle area{static_cast<float>(kPlayerX),
                         static_cast<float>(kBoardY),
                         static_cast<float>(kGrid), static_cast<float>(kGrid)};
    DrawRectangleRec(area, Fade(kSmoke, 0.35f));
    TextCentered("ДЫМОВАЯ ЗАВЕСА", kPlayerX + kGrid / 2.0f,
                 kBoardY + kGrid / 2.0f - 18, 30, kText);
  }

  DrawStatus();
  DrawButtons();
  DrawLog();
}

void GameWindow::DrawLabels(int x) {
  for (int i = 0; i < Board::kSize; ++i) {
    const std::string letter(1, static_cast<char>('A' + i));
    TextCentered(letter, x + i * kCell + kCell / 2.0f, kBoardY - 28, 18,
                 kTextDim);
    const std::string number = std::to_string(i + 1);
    Text(number, x - 10 - TextWidth(number, 18),
         kBoardY + i * kCell + kCell / 2.0f - 10, 18, kTextDim);
  }
}

void GameWindow::DrawBoard(const Board& board, int x, bool is_enemy) {
  // Корабли противника скрыты, пока партия не закончилась.
  const bool hide_ships = is_enemy && game_.phase() != Phase::kGameOver;
  Coord hover{-1, -1};
  const bool has_hover = is_enemy && CanTarget() && HoveredEnemyCell(&hover);

  for (int r = 0; r < Board::kSize; ++r) {
    for (int c = 0; c < Board::kSize; ++c) {
      const Rectangle cell{static_cast<float>(x + c * kCell),
                           static_cast<float>(kBoardY + r * kCell),
                           static_cast<float>(kCell),
                           static_cast<float>(kCell)};
      const Rectangle inner{cell.x + 3, cell.y + 3, cell.width - 6,
                            cell.height - 6};
      const Cell state = board.CellAt(r, c);

      const bool lit = has_hover && InHighlight(hover, r, c);
      DrawRectangleRec(cell, lit ? kWaterHover : kWater);

      if (state == Cell::kShip && !hide_ships) {
        // После поражения уцелевшие корабли противника видны полупрозрачно.
        DrawRectangleRounded(inner, 0.3f, 4,
                             is_enemy ? Fade(kShipColor, 0.6f) : kShipColor);
      } else if (state == Cell::kHit) {
        const bool sunk = board.IsSunkAt(r, c);
        DrawRectangleRounded(inner, 0.3f, 4, sunk ? kSunkColor : kShipColor);
        const float pad = kCell * 0.25f;
        DrawLineEx({cell.x + pad, cell.y + pad},
                   {cell.x + kCell - pad, cell.y + kCell - pad}, 3,
                   kHitColor);
        DrawLineEx({cell.x + kCell - pad, cell.y + pad},
                   {cell.x + pad, cell.y + kCell - pad}, 3, kHitColor);
      } else if (state == Cell::kMiss) {
        DrawCircleV({cell.x + kCell / 2.0f, cell.y + kCell / 2.0f},
                    kCell * 0.11f, kMissColor);
      }
      DrawRectangleLinesEx(cell, 1, kGridLine);
    }
  }
}

void GameWindow::DrawSonarReadings() {
  for (const SonarReading& reading : game_.sonar_readings()) {
    const int r0 = reading.center.row > 0 ? reading.center.row - 1 : 0;
    const int c0 = reading.center.col > 0 ? reading.center.col - 1 : 0;
    const int r1 = reading.center.row < Board::kSize - 1
                       ? reading.center.row + 1
                       : Board::kSize - 1;
    const int c1 = reading.center.col < Board::kSize - 1
                       ? reading.center.col + 1
                       : Board::kSize - 1;
    const Rectangle area{static_cast<float>(kEnemyX + c0 * kCell),
                         static_cast<float>(kBoardY + r0 * kCell),
                         static_cast<float>((c1 - c0 + 1) * kCell),
                         static_cast<float>((r1 - r0 + 1) * kCell)};
    DrawRectangleLinesEx(area, 2, kAccent);
    // Число клеток с кораблями — в жёлтом кружке на углу области.
    const Vector2 badge{area.x + area.width - 4, area.y + 4};
    DrawCircleV(badge, 13, kAccent);
    TextCentered(std::to_string(reading.ships), badge.x, badge.y - 10, 20,
                 kDark);
  }
}

void GameWindow::DrawStatus() {
  std::string text;
  Color color = kText;
  switch (game_.phase()) {
    case Phase::kSetup:
      text = "Расстановка: перемешайте корабли или начинайте бой";
      break;
    case Phase::kPlayerTurn:
      if (mode_ == Mode::kSonar) {
        text = "Сонар: выберите центр квадрата 3×3 (правая кнопка — отмена)";
      } else if (mode_ == Mode::kTorpedoRow) {
        text = "Торпеда: выберите строку на поле противника";
      } else if (mode_ == Mode::kTorpedoColumn) {
        text = "Торпеда: выберите столбец на поле противника";
      } else {
        text = "Ваш ход — щёлкните по клетке на поле противника";
      }
      color = mode_ == Mode::kShoot ? kText : kAccent;
      break;
    case Phase::kComputerTurn:
      text = "Ход компьютера…";
      color = kTextDim;
      break;
    case Phase::kCounterattack:
      text = "КОНТРАТАКА! Ответный выстрел по полю противника";
      color = kAccent;
      break;
    case Phase::kGameOver:
      text = game_.player_won() ? "ПОБЕДА! Флот противника уничтожен"
                                : "ПОРАЖЕНИЕ. Ваш флот потоплен";
      color = game_.player_won() ? kWin : kHitColor;
      break;
  }
  TextCentered(text, kWindowWidth / 2.0f, 568, 26, color);
}

void GameWindow::DrawButtons() {
  const Vector2 mouse = GetMousePosition();
  for (const Button& button : MakeButtons()) {
    Color fill = kButton;
    if (!button.enabled) {
      fill = kButtonDisabled;
    } else if (button.active) {
      fill = kButtonActive;
    } else if (CheckCollisionPointRec(mouse, button.rect)) {
      fill = kButtonHover;
    }
    DrawRectangleRounded(button.rect, 0.25f, 6, fill);
    TextCentered(button.label, button.rect.x + button.rect.width / 2.0f,
                 button.rect.y + button.rect.height / 2.0f - 11, 20,
                 button.enabled ? kText : kTextDim);
  }
}

void GameWindow::DrawLog() {
  const std::vector<std::string>& log = game_.log();
  const int kLines = 5;
  const int first = static_cast<int>(log.size()) > kLines
                        ? static_cast<int>(log.size()) - kLines
                        : 0;
  float y = 684;
  for (int i = first; i < static_cast<int>(log.size()); ++i) {
    const bool newest = i == static_cast<int>(log.size()) - 1;
    Text(log[i], 60, y, 19, newest ? kText : kTextDim);
    y += 24;
  }
}

void GameWindow::Text(const std::string& text, float x, float y, float size,
                      Color color) {
  DrawTextEx(font_, text.c_str(), {x, y}, size, 1.0f, color);
}

void GameWindow::TextCentered(const std::string& text, float center_x,
                              float y, float size, Color color) {
  Text(text, center_x - TextWidth(text, size) / 2.0f, y, size, color);
}

float GameWindow::TextWidth(const std::string& text, float size) {
  return MeasureTextEx(font_, text.c_str(), size, 1.0f).x;
}

}  // namespace

void RunGameWindow(Game& game) {
  GameWindow window(game);
  window.Run();
}
