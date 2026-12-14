#pragma once

/*
 * вывод на экран
 *
 * печатает цветные коды, поле, главное меню, приглашение к ходу и итог партии
 */

#include <cstdint>
#include "Board.h"
#include "Game.h"

enum class PlayerColor { Red, Yellow, Green, Cyan, Magenta, None, Count };

constexpr int32_t playerColorCount = static_cast<int32_t>(PlayerColor::Count);

struct PlayerColors {
    PlayerColor playerOne = PlayerColor::Red;
    PlayerColor playerTwo = PlayerColor::Yellow;

    PlayerColor Get(Cell player) const;
    bool HasColor() const;
};

// возвращает код красного цвета или пустую строку, если цвет выключен
const char* GetRedCode(const bool useColor);

// возвращает код желтого цвета или пустую строку, если цвет выключен
const char* GetYellowCode(const bool useColor);

// возвращает код зеленого цвета или пустую строку, если цвет выключен
const char* GetGreenCode(const bool useColor);

// возвращает код голубого цвета или пустую строку, если цвет выключен
const char* GetCyanCode(const bool useColor);

// возвращает код пурпурного цвета или пустую строку, если цвет выключен
const char* GetMagentaCode(const bool useColor);

// возвращает код сброса цвета или пустую строку, если цвет выключен
const char* GetResetCode(const bool useColor);

// возвращает код выбранного цвета игрока
// контракт: player это PlayerOne или PlayerTwo
const char* GetPlayerCode(const Cell player, const PlayerColors& colors);

// возвращает код синего фона с белым текстом для сетки крупного поля или
// пустую строку, если цвет выключен
const char* GetGridCode(const bool useColor);

// возвращает код фона и текста фишки или пустую строку для ячейки без цвета
const char* GetDiscCode(const Cell cell, const PlayerColors& colors);

// возвращает код очистки экрана и истории терминала с возвратом курсора
// в левый верхний угол
const char* GetClearCode();

// возвращает символ ячейки: точка, X или O
char GetCellSymbol(const Cell cell);

// возвращает строку line фишки крупного поля шириной 5 символов: рисунок X для
// игрока 1 и ромб для игрока 2, для пустой ячейки пробелы
// контракт: line равно 0 или 1
const char* GetDiscLine(const Cell cell, const int32_t line);

// печатает сообщение об ошибке красным цветом и перевод строки
// контракт: message не равно nullptr и оканчивается нуль символом
void PrintError(const char* message, const bool useColor);

// печатает ячейку компактного поля: пробел и символ
void PrintCell(const Cell cell);

// печатает во всю ширину поля полосу сетки крупного поля
void PrintGridBar(const bool useColor);

// печатает крупное цветное поле: номера столбцов в верхней полосе сетки, ячейки
// по две строки и полосу сетки после каждого ряда
void PrintColorBoard(const Board& board, const PlayerColors& colors);

// печатает поле: с цветом крупное цветное, без цвета пустую строку и поле по
// шаблону из документа
void PrintBoard(const Board& board, const PlayerColors& colors);

// печатает главное меню без приглашения к вводу
void PrintMainMenu(const Game& game, const PlayerColors& colors);

// печатает игроков и их текущие цвета для выбора игрока
void PrintPlayerColors(const Game& game, const PlayerColors& colors);

// печатает доступные варианты и текущий цвет выбранного игрока
void PrintColorOptions(const Game& game, const Cell player,
                       const PlayerColor current, const PlayerColor* options,
                       const int32_t optionCount);

// печатает приглашение к ходу: номер хода, имя игрока и список команд
void PrintPrompt(const Game& game, const PlayerColors& colors);

// печатает итог партии: победитель с номером хода или ничья
// контракт: result это Won или Drawn
void PrintResult(const Game& game, const MoveResult result,
                 const PlayerColors& colors);
