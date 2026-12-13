/*
 * главное меню и партия
 *
 * реализация учета конца партии, хода в столбец, партии и главного меню
 */

#include <iostream>
#include "GameCache.h"
#include "Input.h"
#include "Menu.h"
#include "Render.h"
#include "Scoreboard.h"

void ApplyGameEnd(const Game& game, const MoveResult result,
                  Scoreboard& scoreboard, GameCache& cache) {
    Cell winner = Cell::Empty;
    if (result == MoveResult::Won) {
        winner = game.GetCurrentPlayer();
    }
    const char* nameOne = game.GetPlayerName(Cell::PlayerOne);
    const char* nameTwo = game.GetPlayerName(Cell::PlayerTwo);
    scoreboard.AddResult(nameOne, nameTwo, winner);
    // сохранение нужно для паузы, после конца партии слот очищается
    cache.ResetCache();
}

bool ProcessColumn(Game& game, Scoreboard& scoreboard, GameCache& cache,
                   const int32_t column, const bool useColor) {
    const MoveResult result = game.ApplyMove(column - 1);
    if (result == MoveResult::Rejected) {
        std::cout << GetRedCode(useColor) << "Столбец " << column
                  << " полон, выберите другой." << GetResetCode(useColor)
                  << '\n';
        return false;
    }
    PrintBoard(game.GetBoard(), useColor);
    if (result == MoveResult::Continues) {
        return false;
    }
    PrintResult(game, result, useColor);
    ApplyGameEnd(game, result, scoreboard, cache);
    return true;
}

GameEnd RunGame(Game& game, Scoreboard& scoreboard, GameCache& cache,
                const bool useColor) {
    GameEnd end = GameEnd::Aborted;
    bool finished = false;
    PrintBoard(game.GetBoard(), useColor);
    while (!finished) {
        int32_t column = 0;
        const MoveKind kind = ReadMove(game, useColor, column);
        // после проверок команд остается ход в столбец
        if (kind == MoveKind::Quit) {
            end = GameEnd::Quit;
            finished = true;
        } else if (kind == MoveKind::Menu) {
            finished = true;
        } else if (kind == MoveKind::Save) {
            cache.CacheGame(game);
            std::cout << "Партия сохранена.\n";
        } else if (ProcessColumn(game, scoreboard, cache, column, useColor)) {
            end = GameEnd::Finished;
            finished = true;
        }
    }
    return end;
}

void RunMenu() {
    Game game;
    Scoreboard scoreboard;
    GameCache cache;
    bool useColor = true;
    Cell nextFirstPlayer = Cell::PlayerOne;
    bool finished = false;
    while (!finished) {
        PrintMainMenu(game, useColor);
        const MenuItem choice = ReadMenuChoice(useColor);
        bool isReady = false;
        if (choice == MenuItem::Exit) {
            finished = true;
        } else if (choice == MenuItem::Names) {
            finished = ReadNames(game, useColor) == InputStatus::Quit;
        } else if (choice == MenuItem::Scores) {
            scoreboard.PrintScores();
        } else if (choice == MenuItem::Color) {
            useColor = !useColor;
        } else if (choice == MenuItem::Play) {
            game.ResetGame(nextFirstPlayer);
            isReady = true;
        } else {
            // остался пункт загрузить игру, при пустом слоте партии нет
            isReady = cache.TryReadGame(game);
            if (!isReady) {
                PrintError("Нет сохранённой партии.", useColor);
            }
        }
        if (isReady) {
            const GameEnd end = RunGame(game, scoreboard, cache, useColor);
            finished = end == GameEnd::Quit;
            if (end == GameEnd::Finished) {
                // право первого хода получает тот, кто не начинал партию
                if (game.GetFirstPlayer() == Cell::PlayerOne) {
                    nextFirstPlayer = Cell::PlayerTwo;
                } else {
                    nextFirstPlayer = Cell::PlayerOne;
                }
            }
        }
    }
    std::cout << "До свидания!\n";
}
