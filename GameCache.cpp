/*
 * сохранение партии в памяти
 *
 * реализация слота сохранения
 */

#include "GameCache.h"

void GameCache::CacheGame(const Game& game) {
    savedGame = game;
    hasGame = true;
}

bool GameCache::TryReadGame(Game& outGame) const {
    if (!hasGame) {
        return false;
    }
    outGame = savedGame;
    return true;
}

void GameCache::ResetCache() {
    hasGame = false;
}
