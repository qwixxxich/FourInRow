#pragma once

/*
 * имена игроков
 *
 * имя хранится в массиве char с нуль символом в конце, функции копируют и
 * сравнивают имена вручную
 */

#include <cstddef>

constexpr std::size_t maxNameLength = 20;                // байт в имени
constexpr std::size_t nameCapacity = maxNameLength + 1;  // размер массива имени

// копирует имя в массив на capacity байт, длинное имя обрезается
// контракт: указатели не равны nullptr, name оканчивается нуль символом,
// capacity не меньше единицы
void SetName(const char* name, char* outName, const std::size_t capacity);

// true, если имена совпадают побайтно
// контракт: указатели не равны nullptr, оба имени лежат в массивах на
// nameCapacity байт и оканчиваются нуль символом
bool IsSameName(const char* first, const char* second);

// считает ширину имени в символах utf восемь, а не в байтах
// контракт: name не равно nullptr и оканчивается нуль символом
std::size_t CalculateNameWidth(const char* name);
