// main.cpp — точка входа: создаёт партию и открывает окно.
// Ответственный: Участник 1 (ветка feature/gui).

#include <ctime>

#include "game.h"
#include "gui.h"

int main() {
  Game game(static_cast<unsigned>(std::time(nullptr)));
  RunGameWindow(game);
  return 0;
}
