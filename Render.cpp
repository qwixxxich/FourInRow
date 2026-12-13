/*
 * вывод на экран
 *
 * выбор цветов и символов, печать одной ячейки и сообщения об ошибке
 */

#include <cstdint>
#include <iostream>
#include "Render.h"

const char* GetRedCode(const bool useColor) {
    return useColor ? "\x1b[31m" : "";
}

const char* GetYellowCode(const bool useColor) {
    return useColor ? "\x1b[33m" : "";
}

const char* GetGreenCode(const bool useColor) {
    return useColor ? "\x1b[32m" : "";
}

const char* GetCyanCode(const bool useColor) {
    return useColor ? "\x1b[36m" : "";
}

const char* GetResetCode(const bool useColor) {
    return useColor ? "\x1b[0m" : "";
}

const char* GetPlayerCode(const Cell player, const bool useColor) {
    if (player == Cell::PlayerOne) {
        return GetRedCode(useColor);
    }
    return GetYellowCode(useColor);
}

char GetCellSymbol(const Cell cell) {
    if (cell == Cell::PlayerOne) {
        return 'X';
    }
    if (cell == Cell::PlayerTwo) {
        return 'O';
    }
    return '.';
}

void PrintError(const char* message, const bool useColor) {
    std::cout << GetRedCode(useColor) << message << GetResetCode(useColor)
              << '\n';
}

void PrintCell(const Cell cell, const bool useColor) {
    std::cout << ' ';
    // пустая ячейка без цвета, фишка игрока в цвете игрока
    if (cell == Cell::Empty) {
        std::cout << GetCellSymbol(cell);
        return;
    }
    std::cout << GetPlayerCode(cell, useColor) << GetCellSymbol(cell)
              << GetResetCode(useColor);
}

void PrintBoard(const Board& board, const bool useColor) {
    const char* green = GetGreenCode(useColor);
    const char* cyan = GetCyanCode(useColor);
    const char* reset = GetResetCode(useColor);
    std::cout << '\n';
    std::cout << cyan << "  1 2 3 4 5 6 7" << reset << '\n';
    // верхний ряд печатается первым, поэтому ряды идут сверху вниз
    for (int32_t step = 0; step < boardRows; ++step) {
        const int32_t row = boardRows - 1 - step;
        std::cout << green << '|' << reset;
        for (int32_t column = 0; column < boardColumns; ++column) {
            PrintCell(board.GetCell(row, column), useColor);
        }
        std::cout << green << " |" << reset << '\n';
    }
    std::cout << green << "+---------------+" << reset << '\n';
}
