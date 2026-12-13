#pragma once

/*
 * таблица рекордов
 *
 * хранит в памяти победы и партии игроков по имени, показывает лучших по
 * числу побед
 */

#include <cstddef>
#include <cstdint>
#include "Board.h"
#include "Name.h"

constexpr int32_t maxEntries = 10;  // записей в таблице

// запись таблицы: имя игрока, число побед и число партий
struct ScoreEntry {
    char name[nameCapacity] = {};
    int32_t wins = 0;
    int32_t games = 0;
};

// печатает число, выровненное вправо по ширине width
void PrintNumber(const int32_t value, const int32_t width);

// печатает одну строку таблицы, place это номер строки
void PrintEntry(const int32_t place, const ScoreEntry& entry);

// таблица рекордов на maxEntries записей, записи лежат в порядке добавления
class Scoreboard {
private:
    ScoreEntry entries[maxEntries] = {};
    int32_t entryCount = 0;

    // возвращает номер записи с таким именем или минус один, если ее нет
    // контракт: name не равно nullptr и оканчивается нуль символом
    int32_t FindEntry(const char* name) const;

    // true, если запись first стоит в показе выше записи second
    // больше побед выше, при равных победах выше та, где меньше партий
    bool IsBetterEntry(const int32_t first, const int32_t second) const;

    // записывает в outOrder номера первых size записей в порядке показа
    // контракт: outOrder не равно nullptr, size не больше числа записей,
    // outOrder вмещает size номеров
    void CalculateDisplayOrder(int32_t* outOrder, const std::size_t size) const;

    // возвращает запись, которую вытесняют, это последняя в порядке показа
    // запись, не принадлежащая ни nameOne, ни nameTwo
    // контракт: указатели не равны nullptr, строки оканчиваются нуль символом
    int32_t FindEvictedEntry(const char* nameOne, const char* nameTwo) const;

    // добавляет запись без побед и партий в конец и возвращает ее номер
    // если таблица полна, сначала вытесняет запись по FindEvictedEntry
    // контракт: указатели не равны nullptr, строки оканчиваются нуль символом
    int32_t AddEntry(const char* name, const char* nameOne,
                     const char* nameTwo);

    // учитывает партию одного игрока, nameOne и nameTwo это игроки партии
    // контракт: указатели не равны nullptr, строки оканчиваются нуль символом
    void AddPlayerResult(const char* name, const bool isWinner,
                         const char* nameOne, const char* nameTwo);

public:
    // учитывает завершенную партию, winner это PlayerOne, PlayerTwo или Empty
    // при ничьей, nameOne и nameTwo это имена игрока 1 и игрока 2
    // контракт: указатели не равны nullptr, строки оканчиваются нуль символом
    void AddResult(const char* nameOne, const char* nameTwo, const Cell winner);

    // печатает таблицу рекордов или сообщение, что рекордов нет
    void PrintScores() const;
};
