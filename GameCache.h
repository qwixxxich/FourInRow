#pragma once

/*
 * сохранение партии в памяти
 *
 * слот хранит одну копию партии, пока работает программа
 */

#include "Game.h"

// слот сохранения: одна партия и признак, что слот не пуст
class GameCache {
private:
    Game savedGame;
    bool hasGame = false;

public:
    // записывает копию партии в слот, прежняя запись заменяется
    void CacheGame(const Game& game);

    // true, если слот не пуст, тогда outGame получает копию сохраненной партии
    // при пустом слоте outGame не меняется
    bool TryReadGame(Game& outGame) const;

    // очищает слот
    void ResetCache();
};
