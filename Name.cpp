/*
 * имена игроков
 *
 * реализация копирования, сравнения и подсчета ширины имени
 */

#include <cstdint>
#include "Name.h"

void SetName(const char* name, char* outName, const std::size_t capacity) {
    for (std::size_t i = 0; i < capacity - 1; ++i) {
        outName[i] = name[i];
        if (name[i] == '\0') {
            return;
        }
    }
    outName[capacity - 1] = '\0';
}

bool IsSameName(const char* first, const char* second) {
    for (std::size_t i = 0; i < nameCapacity; ++i) {
        if (first[i] != second[i]) {
            return false;
        }
        if (first[i] == '\0') {
            return true;
        }
    }
    return true;
}

std::size_t CalculateNameWidth(const char* name) {
    std::size_t width = 0;
    for (const char* p = name; *p != '\0'; ++p) {
        const uint8_t byte = static_cast<uint8_t>(*p);
        // байты продолжения символа лежат от 128 до 191, их не считаем
        if (byte < 128 || byte > 191) {
            ++width;
        }
    }
    return width;
}
