// main.cpp — точка входа: запуск игры. Автор: Богдан.

#include <ctime>

#include "game.h"
#include "gui.h"

int main() {
  Game game(static_cast<unsigned>(std::time(nullptr)));
  RunGameWindow(game);
  return 0;
}
