/*
 * таблица рекордов
 *
 * реализация учета партий, вытеснения записей и печати таблицы
 */

#include <iostream>
#include "Scoreboard.h"

constexpr int32_t maxDigitSteps = 9;  // шагов подсчета цифр числа

int32_t Scoreboard::FindEntry(const char* name) const {
    for (int32_t i = 0; i < entryCount; ++i) {
        if (IsSameName(entries[i].name, name)) {
            return i;
        }
    }
    return -1;
}

bool Scoreboard::IsBetterEntry(const int32_t first,
                               const int32_t second) const {
    if (entries[first].wins != entries[second].wins) {
        return entries[first].wins > entries[second].wins;
    }
    return entries[first].games < entries[second].games;
}

void Scoreboard::CalculateDisplayOrder(int32_t* outOrder,
                                       const std::size_t size) const {
    for (std::size_t i = 0; i < size; ++i) {
        outOrder[i] = static_cast<int32_t>(i);
    }
    // сортировка вставками: запись сдвигается влево, пока она лучше соседа
    // равные записи не меняются местами, поэтому порядок добавления сохраняется
    for (std::size_t i = 1; i < size; ++i) {
        for (std::size_t step = 0; step < i; ++step) {
            const std::size_t j = i - step;
            if (IsBetterEntry(outOrder[j], outOrder[j - 1])) {
                const int32_t moved = outOrder[j];
                outOrder[j] = outOrder[j - 1];
                outOrder[j - 1] = moved;
            }
        }
    }
}

int32_t Scoreboard::FindEvictedEntry(const char* nameOne,
                                     const char* nameTwo) const {
    int32_t order[maxEntries] = {};
    CalculateDisplayOrder(order, static_cast<std::size_t>(entryCount));
    // обход идет с конца порядка показа
    for (int32_t step = 0; step < entryCount; ++step) {
        const int32_t place = entryCount - 1 - step;
        const char* name = entries[order[place]].name;
        if (!IsSameName(name, nameOne) && !IsSameName(name, nameTwo)) {
            return order[place];
        }
    }
    return -1;
}

int32_t Scoreboard::AddEntry(const char* name, const char* nameOne,
                             const char* nameTwo) {
    if (entryCount == maxEntries) {
        // в таблице десять записей, а игроков в партии двое, значит вытеснять
        // всегда есть кого
        const int32_t evicted = FindEvictedEntry(nameOne, nameTwo);
        for (int32_t i = evicted; i < entryCount - 1; ++i) {
            entries[i] = entries[i + 1];
        }
        --entryCount;
    }
    SetName(name, entries[entryCount].name, nameCapacity);
    entries[entryCount].wins = 0;
    entries[entryCount].games = 0;
    ++entryCount;
    return entryCount - 1;
}

void Scoreboard::AddPlayerResult(const char* name, const bool isWinner,
                                 const char* nameOne, const char* nameTwo) {
    int32_t index = FindEntry(name);
    if (index < 0) {
        index = AddEntry(name, nameOne, nameTwo);
    }
    ++entries[index].games;
    if (isWinner) {
        ++entries[index].wins;
    }
}

void Scoreboard::AddResult(const char* nameOne, const char* nameTwo,
                           const Cell winner) {
    // сначала учитывается победитель, при ничьей сначала игрок 1
    if (winner == Cell::PlayerTwo) {
        AddPlayerResult(nameTwo, true, nameOne, nameTwo);
        AddPlayerResult(nameOne, false, nameOne, nameTwo);
    } else {
        AddPlayerResult(nameOne, winner == Cell::PlayerOne, nameOne, nameTwo);
        AddPlayerResult(nameTwo, false, nameOne, nameTwo);
    }
}

void PrintNumber(const int32_t value, const int32_t width) {
    // каждый шаг отбрасывает одну цифру, у числа int32 их не больше десяти
    int32_t digits = 1;
    int32_t rest = value;
    for (int32_t step = 0; step < maxDigitSteps; ++step) {
        if (rest >= 10) {
            ++digits;
            rest = rest / 10;
        }
    }
    for (int32_t space = digits; space < width; ++space) {
        std::cout << ' ';
    }
    std::cout << value;
}

void PrintEntry(const int32_t place, const ScoreEntry& entry) {
    PrintNumber(place, 2);
    std::cout << "  " << entry.name;
    // имя дополняется пробелами до ширины в maxNameLength символов
    const std::size_t nameWidth = CalculateNameWidth(entry.name);
    for (std::size_t width = nameWidth; width < maxNameLength; ++width) {
        std::cout << ' ';
    }
    std::cout << "   ";
    PrintNumber(entry.wins, 5);
    std::cout << "  ";
    PrintNumber(entry.games, 6);
    std::cout << '\n';
}

void Scoreboard::PrintScores() const {
    if (entryCount == 0) {
        std::cout << "Рекордов пока нет.\n";
        return;
    }
    int32_t order[maxEntries] = {};
    CalculateDisplayOrder(order, static_cast<std::size_t>(entryCount));
    std::cout << "=== ТАБЛИЦА РЕКОРДОВ ===\n";
    std::cout << " №  Имя                    Побед  Партий\n";
    for (int32_t place = 0; place < entryCount; ++place) {
        PrintEntry(place + 1, entries[order[place]]);
    }
}
