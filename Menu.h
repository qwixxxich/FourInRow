#pragma once

/*
 * главное меню и партия
 *
 * связывает ввод, правила игры, вывод, таблицу рекордов и слот сохранения
 */

#include <cstdint>
#include "Game.h"

// классы других модулей, здесь они нужны только по ссылке
class GameCache;
class Scoreboard;

// чем закончилась партия: доиграна, прервана командой m, выход из программы
enum class GameEnd { Finished, Aborted, Quit };

// применяет конец партии: учитывает ее в таблице рекордов и очищает слот
// сохранения
void ApplyGameEnd(const Game& game, const MoveResult result,
                  Scoreboard& scoreboard, GameCache& cache);

// бросает фишку в столбец от 1 до 7, печатает поле и итог
// true, если партия закончилась
bool ProcessColumn(Game& game, Scoreboard& scoreboard, GameCache& cache,
                   const int32_t column, const bool useColor);

// ведет партию до победы, ничьей, команды m или выхода
GameEnd RunGame(Game& game, Scoreboard& scoreboard, GameCache& cache,
                const bool useColor);

// ведет главное меню до выхода из программы
void RunMenu();
