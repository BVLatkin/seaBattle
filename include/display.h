#ifndef SEABATTLE_DISPLAY_H_
#define SEABATTLE_DISPLAY_H_

#include <string>

#include "board.h"

namespace ui {

// Печатает два поля рядом: своё (корабли видны) и поле противника
// (видны только попадания и промахи).
void PrintBoards(const Board& player, const Board& enemy);

// Читает ход игрока вида "B7" или "b7". При ошибке ввода просит повторить.
// Возвращает false, если игрок ввёл "q" (выход из игры).
bool ReadShot(Coord* shot);

// Выводит сообщение на отдельной строке.
void ShowMessage(const std::string& message);

// Задаёт вопрос и ждёт ответа y/n. Возвращает true для "y".
bool AskYesNo(const std::string& question);

}

#endif
