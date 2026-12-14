/*
 * вывод на экран
 *
 * реализация печати цвета, поля, главного меню, приглашения и итога партии
 */

#include <cstdint>
#include <iostream>
#include "Render.h"

constexpr int32_t cellHeight = 2;  // строк в ячейке крупного поля

// ширина крупного поля: 7 ячеек по 5 символов и 8 перегородок по 2
constexpr int32_t boardWidth = 51;

namespace {

struct ColorStyle {
    const char* name;
    const char* textCode;
    const char* discCode;
};

constexpr ColorStyle colorStyles[] = {
    {"Красный", "\x1b[31m", "\x1b[41;97m"},
    {"Жёлтый", "\x1b[33m", "\x1b[43;30m"},
    {"Зелёный", "\x1b[32m", "\x1b[42;30m"},
    {"Голубой", "\x1b[36m", "\x1b[46;30m"},
    {"Пурпурный", "\x1b[35m", "\x1b[45;97m"},
    {"Без цвета", "", ""},
};
static_assert(sizeof(colorStyles) / sizeof(colorStyles[0]) == playerColorCount);

const ColorStyle& GetColorStyle(const PlayerColor color) {
    return colorStyles[static_cast<int32_t>(color)];
}

}

PlayerColor PlayerColors::Get(const Cell player) const {
    return player == Cell::PlayerOne ? playerOne : playerTwo;
}

bool PlayerColors::HasColor() const {
    return playerOne != PlayerColor::None || playerTwo != PlayerColor::None;
}

const char* GetRedCode(const bool useColor) {
    return useColor ? GetColorStyle(PlayerColor::Red).textCode : "";
}

const char* GetYellowCode(const bool useColor) {
    return useColor ? GetColorStyle(PlayerColor::Yellow).textCode : "";
}

const char* GetGreenCode(const bool useColor) {
    return useColor ? GetColorStyle(PlayerColor::Green).textCode : "";
}

const char* GetCyanCode(const bool useColor) {
    return useColor ? GetColorStyle(PlayerColor::Cyan).textCode : "";
}

const char* GetMagentaCode(const bool useColor) {
    return useColor ? GetColorStyle(PlayerColor::Magenta).textCode : "";
}

const char* GetResetCode(const bool useColor) {
    return useColor ? "\x1b[0m" : "";
}

const char* GetPlayerCode(const Cell player, const PlayerColors& colors) {
    return GetColorStyle(colors.Get(player)).textCode;
}

const char* GetGridCode(const bool useColor) {
    return useColor ? "\x1b[44;97m" : "";
}

const char* GetDiscCode(const Cell cell, const PlayerColors& colors) {
    return cell == Cell::Empty ? "" : GetColorStyle(colors.Get(cell)).discCode;
}

const char* GetClearCode() {
    return "\x1b[H\x1b[2J\x1b[3J";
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

const char* GetDiscLine(const Cell cell, const int32_t line) {
    if (cell == Cell::PlayerOne) {
        return line == 0 ? " \\ / " : " / \\ ";
    }
    if (cell == Cell::PlayerTwo) {
        return line == 0 ? " /-\\ " : " \\-/ ";
    }
    return "     ";
}

void PrintError(const char* message, const bool useColor) {
    std::cout << GetRedCode(useColor) << message << GetResetCode(useColor)
              << '\n';
}

void PrintCell(const Cell cell) {
    std::cout << ' ' << GetCellSymbol(cell);
}

void PrintGridBar(const bool useColor) {
    std::cout << GetGridCode(useColor);
    for (int32_t i = 0; i < boardWidth; ++i) {
        std::cout << ' ';
    }
    std::cout << GetResetCode(useColor) << '\n';
}

void PrintColorBoard(const Board& board, const PlayerColors& colors) {
    const char* grid = GetGridCode(true);
    const char* reset = GetResetCode(true);
    // номер столбца стоит по центру ячейки из пяти символов
    std::cout << grid << "  ";
    for (int32_t column = 0; column < boardColumns; ++column) {
        std::cout << "  " << column + 1 << "    ";
    }
    std::cout << reset << '\n';
    // верхний ряд печатается первым, поэтому ряды идут сверху вниз
    for (int32_t step = 0; step < boardRows; ++step) {
        const int32_t row = boardRows - 1 - step;
        for (int32_t line = 0; line < cellHeight; ++line) {
            std::cout << grid << "  " << reset;
            for (int32_t column = 0; column < boardColumns; ++column) {
                const Cell cell = board.GetCell(row, column);
                std::cout << GetDiscCode(cell, colors)
                          << GetDiscLine(cell, line) << reset << grid << "  "
                          << reset;
            }
            std::cout << '\n';
        }
        PrintGridBar(true);
    }
}

void PrintBoard(const Board& board, const PlayerColors& colors) {
    if (colors.HasColor()) {
        PrintColorBoard(board, colors);
        return;
    }
    std::cout << '\n';
    std::cout << "  1 2 3 4 5 6 7\n";
    // верхний ряд печатается первым, поэтому ряды идут сверху вниз
    for (int32_t step = 0; step < boardRows; ++step) {
        const int32_t row = boardRows - 1 - step;
        std::cout << '|';
        for (int32_t column = 0; column < boardColumns; ++column) {
            PrintCell(board.GetCell(row, column));
        }
        std::cout << " |\n";
    }
    std::cout << "+---------------+\n";
}

void PrintMainMenu(const Game& game, const PlayerColors& colors) {
    const bool useColor = colors.HasColor();
    const char* green = GetGreenCode(useColor);
    const char* cyan = GetCyanCode(useColor);
    const char* reset = GetResetCode(useColor);
    std::cout << green << "=== ЧЕТЫРЕ В РЯД ===" << reset << '\n';
    std::cout << "Игроки: " << GetPlayerCode(Cell::PlayerOne, colors)
              << game.GetPlayerName(Cell::PlayerOne)
              << " (X)" << reset << " и " << GetPlayerCode(Cell::PlayerTwo, colors)
              << game.GetPlayerName(Cell::PlayerTwo) << " (O)" << reset
              << '\n';
    std::cout << cyan << "1. Ввести имена игроков" << reset << '\n';
    std::cout << cyan << "2. Начать игру" << reset << '\n';
    std::cout << cyan << "3. Загрузить сохранённую игру" << reset << '\n';
    std::cout << cyan << "4. Таблица рекордов" << reset << '\n';
    std::cout << cyan << "5. Настройка цвета игроков" << reset << '\n';
    std::cout << cyan << "0. Выход" << reset << '\n';
}

void PrintPlayerColors(const Game& game, const PlayerColors& colors) {
    const Cell players[] = {Cell::PlayerOne, Cell::PlayerTwo};
    const char* reset = GetResetCode(colors.HasColor());
    std::cout << "=== НАСТРОЙКА ЦВЕТА ИГРОКОВ ===\n";
    for (int32_t i = 0; i < 2; ++i) {
        const Cell player = players[i];
        const ColorStyle& style = GetColorStyle(colors.Get(player));
        std::cout << i + 1 << ". " << game.GetPlayerName(player)
                  << " (" << GetCellSymbol(player) << ") — "
                  << style.textCode << style.name << reset << '\n';
    }
    std::cout << "0. Назад\n";
}

void PrintColorOptions(const Game& game, const Cell player,
                       const PlayerColor current, const PlayerColor* options,
                       const int32_t optionCount) {
    std::cout << "Цвет фишек — " << game.GetPlayerName(player)
              << " (" << GetCellSymbol(player) << ")\n";
    for (int32_t i = 0; i < optionCount; ++i) {
        const ColorStyle& style = GetColorStyle(options[i]);
        std::cout << i + 1 << ". " << style.textCode << style.name
                  << GetResetCode(style.textCode[0] != '\0');
        if (options[i] == current) {
            std::cout << " (текущий)";
        }
        std::cout << '\n';
    }
    std::cout << "0. Назад\n";
}

void PrintPrompt(const Game& game, const PlayerColors& colors) {
    const bool useColor = colors.HasColor();
    const Cell player = game.GetCurrentPlayer();
    const int32_t moveNumber = game.GetBoard().GetDiscCount() + 1;
    const char* reset = GetResetCode(useColor);
    std::cout << "Ход " << moveNumber << ". " << GetPlayerCode(player, colors)
              << game.GetPlayerName(player) << " (" << GetCellSymbol(player)
              << ")" << reset << ", ваш ход.\n";
    std::cout << GetCyanCode(useColor)
              << "Столбец 1-7 | m — в главное меню | s — сохранить | "
              << "q — выйти из игры:" << reset << ' ';
}

void PrintResult(const Game& game, const MoveResult result,
                 const PlayerColors& colors) {
    const bool useColor = colors.HasColor();
    const char* reset = GetResetCode(useColor);
    if (result == MoveResult::Drawn) {
        std::cout << GetCyanCode(useColor) << "Ничья: поле заполнено." << reset
                  << '\n';
        return;
    }
    // после победы current остался у победителя
    const Cell winner = game.GetCurrentPlayer();
    std::cout << GetGreenCode(useColor) << "Победа: " << reset
              << GetPlayerCode(winner, colors) << game.GetPlayerName(winner)
              << " (" << GetCellSymbol(winner) << ")" << reset << " на ходу "
              << game.GetBoard().GetDiscCount() << "!\n";
}
