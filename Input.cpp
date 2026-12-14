/*
 * ввод игрока
 *
 * реализация чтения строки, разбора ввода и диалогов выбора пункта, хода и имен
 */

#include <iostream>
#include "Board.h"
#include "Game.h"
#include "Input.h"
#include "Name.h"
#include "Render.h"

constexpr std::size_t lineCapacity = nameCapacity;  // размер буфера ввода

std::size_t FindTextBegin(const std::string& line) {
    for (std::size_t i = 0; i < line.size(); ++i) {
        if (line[i] != ' ' && line[i] != '\t') {
            return i;
        }
    }
    return line.size();
}

std::size_t FindTextEnd(const std::string& line, const std::size_t begin) {
    std::size_t end = begin;
    // end запоминает место сразу за последним символом, который не пробел
    for (std::size_t i = begin; i < line.size(); ++i) {
        if (line[i] != ' ' && line[i] != '\t') {
            end = i + 1;
        }
    }
    return end;
}

bool IsInputEnded(const ReadStatus status) {
    return status == ReadStatus::End || status == ReadStatus::Error;
}

ReadStatus ReadLine(char* outLine, const std::size_t capacity) {
    outLine[0] = '\0';
    std::string line;
    if (!std::getline(std::cin, line)) {
        // сбой потока отличается от обычного конца ввода
        if (std::cin.bad()) {
            return ReadStatus::Error;
        }
        return ReadStatus::End;
    }
    // в файлах и в консоли windows строка может кончаться символом возврата
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    const std::size_t begin = FindTextBegin(line);
    const std::size_t end = FindTextEnd(line, begin);
    if (end - begin > capacity - 1) {
        return ReadStatus::TooLong;
    }
    for (std::size_t i = begin; i < end; ++i) {
        outLine[i - begin] = line[i];
    }
    outLine[end - begin] = '\0';
    return ReadStatus::Ok;
}

bool IsCommand(const char* text, const char lower, const char upper) {
    if (text[0] == '\0' || text[1] != '\0') {
        return false;
    }
    return text[0] == lower || text[0] == upper;
}

MoveKind ParseMove(const char* text, int32_t& outColumn) {
    if (text[0] == '\0') {
        return MoveKind::Empty;
    }
    // ход и команда это ровно один символ
    if (text[1] != '\0') {
        return MoveKind::Invalid;
    }
    const int32_t number = text[0] - '0';
    if (number >= 1 && number <= boardColumns) {
        outColumn = number;
        return MoveKind::Column;
    }
    if (IsCommand(text, 'm', 'M')) {
        return MoveKind::Menu;
    }
    if (IsCommand(text, 's', 'S')) {
        return MoveKind::Save;
    }
    if (IsCommand(text, 'q', 'Q')) {
        return MoveKind::Quit;
    }
    return MoveKind::Invalid;
}

MenuItem ParseMenuChoice(const char* text) {
    if (text[0] == '\0') {
        return MenuItem::Empty;
    }
    if (text[1] != '\0') {
        return MenuItem::Invalid;
    }
    if (text[0] == '1') {
        return MenuItem::Names;
    }
    if (text[0] == '2') {
        return MenuItem::Play;
    }
    if (text[0] == '3') {
        return MenuItem::Load;
    }
    if (text[0] == '4') {
        return MenuItem::Scores;
    }
    if (text[0] == '5') {
        return MenuItem::Colors;
    }
    if (text[0] == '0' || IsCommand(text, 'q', 'Q')) {
        return MenuItem::Exit;
    }
    return MenuItem::Invalid;
}

MenuItem ReadMenuChoice(const bool useColor) {
    char line[lineCapacity] = {};
    MenuItem choice = MenuItem::Empty;
    bool chosen = false;
    while (!chosen) {
        std::cout << "Выбор: ";
        const ReadStatus status = ReadLine(line, lineCapacity);
        if (IsInputEnded(status)) {
            choice = MenuItem::Exit;
        } else if (status == ReadStatus::TooLong) {
            choice = MenuItem::Invalid;
        } else {
            choice = ParseMenuChoice(line);
        }
        if (choice == MenuItem::Invalid) {
            PrintError("Нет такого пункта меню.", useColor);
        }
        // пустая строка и неверный ввод повторяют запрос
        chosen = choice != MenuItem::Empty && choice != MenuItem::Invalid;
    }
    return choice;
}

int32_t ReadSubmenuChoice(const int32_t lastOption, const bool useColor) {
    char line[2] = {};
    while (true) {
        std::cout << "Выбор: ";
        const ReadStatus status = ReadLine(line, sizeof(line));
        if (IsInputEnded(status) || IsCommand(line, 'q', 'Q')) {
            return -1;
        }
        if (IsCommand(line, 'm', 'M')) {
            return 0;
        }
        const int32_t choice = line[0] - '0';
        if (status == ReadStatus::Ok && choice >= 0 && choice <= lastOption) {
            return choice;
        }
        PrintError("Нет такого пункта меню.", useColor);
    }
}

MoveKind ReadMove(const Game& game, const PlayerColors& colors,
                  int32_t& outColumn) {
    char line[lineCapacity] = {};
    MoveKind kind = MoveKind::Empty;
    bool chosen = false;
    while (!chosen) {
        PrintPrompt(game, colors);
        const ReadStatus status = ReadLine(line, lineCapacity);
        if (IsInputEnded(status)) {
            kind = MoveKind::Quit;
        } else if (status == ReadStatus::TooLong) {
            kind = MoveKind::Invalid;
        } else {
            kind = ParseMove(line, outColumn);
        }
        if (kind == MoveKind::Invalid) {
            PrintError("Введите цифру от 1 до 7, либо m, s или q.",
                       colors.HasColor());
        }
        // пустая строка и неверный ввод повторяют запрос
        chosen = kind != MoveKind::Empty && kind != MoveKind::Invalid;
    }
    return kind;
}

void ReadPause(const bool useColor) {
    char line[lineCapacity] = {};
    std::cout << GetCyanCode(useColor)
              << "Нажмите Enter, чтобы вернуться в меню:"
              << GetResetCode(useColor) << ' ';
    ReadLine(line, lineCapacity);
}

InputStatus ReadName(const int32_t playerNumber, const char* currentName,
                     const char* otherName, const bool useColor,
                     char* outName, const std::size_t capacity) {
    char line[lineCapacity] = {};
    InputStatus status = InputStatus::Done;
    bool accepted = false;
    while (!accepted) {
        std::cout << "Имя Игрока " << playerNumber
                  << " (Enter — оставить текущее имя, m — назад, q — выход): ";
        const ReadStatus readStatus = ReadLine(line, lineCapacity);
        if (IsInputEnded(readStatus) || IsCommand(line, 'q', 'Q')) {
            status = InputStatus::Quit;
            accepted = true;
        } else if (IsCommand(line, 'm', 'M')) {
            status = InputStatus::Back;
            accepted = true;
        } else if (readStatus == ReadStatus::TooLong) {
            PrintError("Имя слишком длинное (не больше 20 байт).", useColor);
        } else {
            // пустая строка оставляет текущее имя
            if (line[0] == '\0') {
                SetName(currentName, outName, capacity);
            } else {
                SetName(line, outName, capacity);
            }
            bool isSame = false;
            if (otherName != nullptr) {
                isSame = IsSameName(outName, otherName);
            }
            if (isSame) {
                PrintError("Имена игроков должны различаться.", useColor);
            }
            accepted = !isSame;
        }
    }
    return status;
}

InputStatus ReadNames(Game& game, const bool useColor) {
    char nameOne[nameCapacity] = {};
    char nameTwo[nameCapacity] = {};
    const char* currentOne = game.GetPlayerName(Cell::PlayerOne);
    const char* currentTwo = game.GetPlayerName(Cell::PlayerTwo);
    InputStatus status = InputStatus::Done;
    status = ReadName(1, currentOne, nullptr, useColor, nameOne, nameCapacity);
    if (status != InputStatus::Done) {
        return status;
    }
    status = ReadName(2, currentTwo, nameOne, useColor, nameTwo, nameCapacity);
    if (status != InputStatus::Done) {
        return status;
    }
    // имена записываются в партию, только когда приняты оба
    game.SetPlayerName(Cell::PlayerOne, nameOne);
    game.SetPlayerName(Cell::PlayerTwo, nameTwo);
    return InputStatus::Done;
}
