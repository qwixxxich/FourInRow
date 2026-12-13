#pragma once

/*
 * вывод на экран
 *
 * печатает цветные коды, новогоднюю гирлянду, поле, главное меню, приглашение
 * к ходу и итог партии
 */

#include <cstdint>
#include "Board.h"
#include "Game.h"

// возвращает код красного цвета или пустую строку, если цвет выключен
const char* GetRedCode(const bool useColor);

// возвращает код желтого цвета или пустую строку, если цвет выключен
const char* GetYellowCode(const bool useColor);

// возвращает код зеленого цвета или пустую строку, если цвет выключен
const char* GetGreenCode(const bool useColor);

// возвращает код голубого цвета или пустую строку, если цвет выключен
const char* GetCyanCode(const bool useColor);

// возвращает код сброса цвета или пустую строку, если цвет выключен
const char* GetResetCode(const bool useColor);

// возвращает код цвета игрока: красный для игрока 1, желтый для игрока 2
// контракт: player это PlayerOne или PlayerTwo
const char* GetPlayerCode(const Cell player, const bool useColor);

// возвращает символ ячейки: точка, X или O
char GetCellSymbol(const Cell cell);

// печатает сообщение об ошибке красным цветом и перевод строки
// контракт: message не равно nullptr и оканчивается нуль символом
void PrintError(const char* message, const bool useColor);

// печатает ячейку с пробелом перед ней, фишки игроков цветные
void PrintCell(const Cell cell, const bool useColor);

// печатает строку новогодней гирлянды из groupCount групп огоньков
// без цвета ничего не печатает, чтобы текст игры остался прежним
void PrintGarland(const int32_t groupCount, const bool useColor);

// печатает пустую строку и поле по шаблону из документа
void PrintBoard(const Board& board, const bool useColor);

// печатает главное меню без приглашения к вводу
void PrintMainMenu(const Game& game, const bool useColor);

// печатает приглашение к ходу: номер хода, имя игрока и список команд
void PrintPrompt(const Game& game, const bool useColor);

// печатает итог партии: победитель с номером хода или ничья
// контракт: result это Won или Drawn
void PrintResult(const Game& game, const MoveResult result,
                 const bool useColor);
