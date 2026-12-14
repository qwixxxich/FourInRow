/*
 * поле игры четыре в ряд
 *
 * реализация поля: гравитация и проверка линии из четырех фишек
 */

#include "Board.h"

constexpr int32_t directionCount = 4;  // направлений для проверки линии

// шаги по направлениям: горизонталь, вертикаль и две диагонали вверх
constexpr int32_t rowSteps[directionCount] = {0, 1, 1, 1};
constexpr int32_t columnSteps[directionCount] = {1, 0, 1, -1};

int32_t Board::AddDisc(const int32_t column, const Cell player) {
    if (column < 0 || column >= boardColumns) {
        return -1;
    }
    // фишка падает в самую нижнюю пустую ячейку столбца
    for (int32_t row = 0; row < boardRows; ++row) {
        if (cells[row][column] == Cell::Empty) {
            cells[row][column] = player;
            ++discCount;
            return row;
        }
    }
    return -1;
}

bool Board::IsFull() const {
    return discCount == boardRows * boardColumns;
}

Cell Board::GetCell(const int32_t row, const int32_t column) const {
    if (row < 0 || row >= boardRows) {
        return Cell::Empty;
    }
    if (column < 0 || column >= boardColumns) {
        return Cell::Empty;
    }
    return cells[row][column];
}

int32_t Board::GetDiscCount() const {
    return discCount;
}

int32_t Board::CalculateChain(const int32_t row, const int32_t column,
                              const int32_t rowStep,
                              const int32_t columnStep) const {
    const Cell player = cells[row][column];
    int32_t count = 0;
    for (int32_t step = 1; step < winLength; ++step) {
        const int32_t nextRow = row + rowStep * step;
        const int32_t nextColumn = column + columnStep * step;
        // за полем GetCell возвращает Empty, поэтому счет там прекращается
        if (GetCell(nextRow, nextColumn) != player) {
            return count;
        }
        ++count;
    }
    return count;
}

bool Board::IsWinningMove(const int32_t row, const int32_t column) const {
    // проверяем только линии через последнюю фишку, других новых линий нет
    for (int32_t direction = 0; direction < directionCount; ++direction) {
        const int32_t rowStep = rowSteps[direction];
        const int32_t columnStep = columnSteps[direction];
        const int32_t ahead = CalculateChain(row, column, rowStep, columnStep);
        const int32_t back = CalculateChain(row, column, -rowStep, -columnStep);
        // фишка может стоять в середине линии, поэтому считаем в обе стороны
        if (1 + ahead + back >= winLength) {
            return true;
        }
    }
    return false;
}
