#pragma once

/*
 * поле игры четыре в ряд
 *
 * хранит фишки, бросает фишку в столбец с гравитацией и проверяет линию из
 * четырех фишек
 */

#include <cstdint>

constexpr int32_t boardColumns = 7;  // столбцов в поле
constexpr int32_t boardRows = 6;     // рядов в поле
constexpr int32_t winLength = 4;     // фишек подряд для победы

// содержимое ячейки: пусто, фишка игрока 1 или фишка игрока 2
enum class Cell { Empty, PlayerOne, PlayerTwo };

// поле 7 на 6, столбцы нумеруются с 0 слева направо, ряды с 0 снизу вверх
class Board {
private:
    Cell cells[boardRows][boardColumns] = {};
    int32_t discCount = 0;

    // считает подряд идущие фишки того же цвета от ячейки в одном направлении,
    // саму ячейку не считает, считает не больше winLength минус один
    int32_t CalculateChain(const int32_t row, const int32_t column,
                           const int32_t rowStep,
                           const int32_t columnStep) const;

public:
    // бросает фишку игрока в столбец и возвращает номер ряда, куда она упала,
    // или минус один, если столбец вне поля или полон, поле при отказе не
    // меняется
    int32_t AddDisc(const int32_t column, const Cell player);

    // true, если все ячейки поля заняты
    bool IsFull() const;

    // возвращает содержимое ячейки, вне поля возвращает Cell::Empty
    Cell GetCell(const int32_t row, const int32_t column) const;

    // возвращает число фишек на поле, это же число сделанных ходов
    int32_t GetDiscCount() const;

    // true, если фишка в ячейке входит в линию из четырех и более фишек
    // контракт: ячейка лежит в поле и занята
    bool IsWinningMove(const int32_t row, const int32_t column) const;
};
