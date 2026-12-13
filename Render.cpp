/*
 * вывод на экран
 *
 * реализация печати цвета, поля, главного меню, приглашения и итога партии
 */

#include <cstdint>
#include <iostream>
#include "Render.h"

constexpr int32_t menuGarlandGroups = 3;   // групп огоньков в гирлянде меню
constexpr int32_t boardGarlandGroups = 2;  // групп огоньков в гирлянде поля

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

void PrintGarland(const int32_t groupCount, const bool useColor) {
    // без цвета гирлянда не печатается, текст игры остается как в описании
    if (!useColor) {
        return;
    }
    const char* reset = GetResetCode(useColor);
    // в группе четыре огонька: красный, желтый, зеленый и голубой
    for (int32_t group = 0; group < groupCount; ++group) {
        std::cout << ' ' << GetRedCode(useColor) << '*' << reset
                  << ' ' << GetYellowCode(useColor) << 'o' << reset
                  << ' ' << GetGreenCode(useColor) << '*' << reset
                  << ' ' << GetCyanCode(useColor) << 'o' << reset;
    }
    std::cout << '\n';
}

void PrintBoard(const Board& board, const bool useColor) {
    const char* green = GetGreenCode(useColor);
    const char* cyan = GetCyanCode(useColor);
    const char* reset = GetResetCode(useColor);
    std::cout << '\n';
    PrintGarland(boardGarlandGroups, useColor);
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

void PrintMainMenu(const Game& game, const bool useColor) {
    const char* colorState = useColor ? "вкл" : "выкл";
    const char* red = GetRedCode(useColor);
    const char* yellow = GetYellowCode(useColor);
    const char* green = GetGreenCode(useColor);
    const char* cyan = GetCyanCode(useColor);
    const char* reset = GetResetCode(useColor);
    PrintGarland(menuGarlandGroups, useColor);
    std::cout << green << "=== ЧЕТЫРЕ В РЯД ===" << reset << '\n';
    std::cout << "Игроки: " << red << game.GetPlayerName(Cell::PlayerOne)
              << " (X)" << reset << " и " << yellow
              << game.GetPlayerName(Cell::PlayerTwo) << " (O)" << reset
              << '\n';
    std::cout << cyan << "1. Ввести имена игроков" << reset << '\n';
    std::cout << cyan << "2. Начать игру" << reset << '\n';
    std::cout << cyan << "3. Загрузить сохранённую игру" << reset << '\n';
    std::cout << cyan << "4. Таблица рекордов" << reset << '\n';
    std::cout << cyan << "5. Цвет: " << colorState << reset << '\n';
    std::cout << cyan << "0. Выход" << reset << '\n';
    PrintGarland(menuGarlandGroups, useColor);
}

void PrintPrompt(const Game& game, const bool useColor) {
    const Cell player = game.GetCurrentPlayer();
    const int32_t moveNumber = game.GetBoard().GetDiscCount() + 1;
    const char* reset = GetResetCode(useColor);
    std::cout << "Ход " << moveNumber << ". " << GetPlayerCode(player, useColor)
              << game.GetPlayerName(player) << " (" << GetCellSymbol(player)
              << ")" << reset << ", ваш ход.\n";
    std::cout << GetCyanCode(useColor)
              << "Столбец 1-7 | m — в главное меню | s — сохранить | "
              << "q — выйти из игры:" << reset << ' ';
}

void PrintResult(const Game& game, const MoveResult result,
                 const bool useColor) {
    const char* reset = GetResetCode(useColor);
    if (result == MoveResult::Drawn) {
        std::cout << GetCyanCode(useColor) << "Ничья: поле заполнено." << reset
                  << '\n';
        return;
    }
    // после победы current остался у победителя
    const Cell winner = game.GetCurrentPlayer();
    std::cout << GetGreenCode(useColor) << "Победа: "
              << game.GetPlayerName(winner) << " (" << GetCellSymbol(winner)
              << ") на ходу " << game.GetBoard().GetDiscCount() << "!" << reset
              << '\n';
}
