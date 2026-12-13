#pragma once

/*
 * партия игры
 *
 * хранит поле, имена игроков, чей сейчас ход и кто ходил первым, ничего не
 * печатает и не читает
 */

#include "Board.h"
#include "Name.h"

// исход хода: отказ, партия продолжается, победа или ничья
enum class MoveResult { Rejected, Continues, Won, Drawn };

// одна партия двух игроков, игрок 1 играет X, игрок 2 играет O
class Game {
private:
    Board board;
    char playerOneName[nameCapacity] = "Игрок 1";
    char playerTwoName[nameCapacity] = "Игрок 2";
    Cell current = Cell::PlayerOne;
    Cell first = Cell::PlayerOne;

public:
    // очищает поле и отдает первый ход игроку firstPlayer, имена остаются
    void ResetGame(const Cell firstPlayer);

    // бросает фишку текущего игрока в столбец от 0 до 6 и сообщает исход
    // после победы или ничьей current остается у ходившего игрока
    // контракт: партия еще не закончена
    MoveResult ApplyMove(const int32_t column);

    // задает имя игрока, player это PlayerOne или PlayerTwo
    // контракт: name не равно nullptr и оканчивается нуль символом
    void SetPlayerName(const Cell player, const char* name);

    // возвращает имя игрока, player это PlayerOne или PlayerTwo
    const char* GetPlayerName(const Cell player) const;

    // возвращает поле партии только для чтения
    const Board& GetBoard() const;

    // возвращает игрока, чей сейчас ход
    Cell GetCurrentPlayer() const;

    // возвращает игрока, который ходил первым в этой партии
    Cell GetFirstPlayer() const;
};
