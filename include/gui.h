// gui.h — окно игры (библиотека raylib).
// Ответственный: Участник 1 (ветка feature/gui).
// Остальным участникам raylib подключать не нужно: окно только вызывает
// методы Game и рисует его состояние.

#ifndef SEABATTLE_GUI_H_
#define SEABATTLE_GUI_H_

#include "game.h"

// Открывает окно и крутит игровой цикл, пока окно не закроют.
void RunGameWindow(Game& game);

#endif  // SEABATTLE_GUI_H_
