/*
 * главное меню и партия
 *
 * реализация учета конца партии, хода в столбец, партии и главного меню
 */

#include <iostream>
#include "Decor.h"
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
    // после конца партии слот очищается, иначе выигрыш засчитывался бы снова
    cache.ResetCache();
}

void PrintGameScreen(const Board& board, const PlayerColors& colors) {
    PrintGameTop(colors.HasColor());
    PrintBoard(board, colors);
}

bool ProcessColumn(Game& game, Scoreboard& scoreboard, GameCache& cache,
                   const int32_t column, const PlayerColors& colors) {
    const MoveResult result = game.ApplyMove(column - 1);
    if (result == MoveResult::Rejected) {
        const bool useColor = colors.HasColor();
        std::cout << GetRedCode(useColor) << "Столбец " << column
                  << " полон, выберите другой." << GetResetCode(useColor)
                  << '\n';
        return false;
    }
    PrintGameScreen(game.GetBoard(), colors);
    if (result == MoveResult::Continues) {
        return false;
    }
    PrintResult(game, result, colors);
    ApplyGameEnd(game, result, scoreboard, cache);
    return true;
}

GameEnd RunGame(Game& game, Scoreboard& scoreboard, GameCache& cache,
                const PlayerColors& colors) {
    GameEnd end = GameEnd::Aborted;
    bool finished = false;
    PrintGameScreen(game.GetBoard(), colors);
    while (!finished) {
        int32_t column = 0;
        const MoveKind kind = ReadMove(game, colors, column);
        // после проверок команд остается ход в столбец
        if (kind == MoveKind::Quit) {
            end = GameEnd::Quit;
            finished = true;
        } else if (kind == MoveKind::Menu) {
            finished = true;
        } else if (kind == MoveKind::Save) {
            cache.CacheGame(game);
            std::cout << "Партия сохранена.\n";
        } else if (ProcessColumn(game, scoreboard, cache, column, colors)) {
            end = GameEnd::Finished;
            finished = true;
            // итог партии остается на экране, пока игрок не нажмет Enter
            ReadPause(colors.HasColor());
        }
    }
    return end;
}

static InputStatus ConfigurePlayerColors(const Game& game, PlayerColors& colors) {
    while (true) {
        const bool useColor = colors.HasColor();
        PrintMenuTop(useColor);
        PrintPlayerColors(game, colors);
        const int32_t playerNumber = ReadSubmenuChoice(2, useColor);
        if (playerNumber < 0) {
            return InputStatus::Quit;
        }
        if (playerNumber == 0) {
            return InputStatus::Back;
        }

        const Cell player = playerNumber == 1 ? Cell::PlayerOne : Cell::PlayerTwo;
        const Cell other = playerNumber == 1 ? Cell::PlayerTwo : Cell::PlayerOne;
        const PlayerColor occupiedColor = colors.Get(other);
        PlayerColor options[playerColorCount] = {};
        int32_t optionCount = 0;
        for (int32_t i = 0; i < playerColorCount; ++i) {
            const PlayerColor color = static_cast<PlayerColor>(i);
            if (color == PlayerColor::None || color != occupiedColor) {
                options[optionCount] = color;
                ++optionCount;
            }
        }

        PrintMenuTop(useColor);
        PrintColorOptions(game, player, colors.Get(player), options, optionCount);
        const int32_t colorNumber = ReadSubmenuChoice(optionCount, useColor);
        if (colorNumber < 0) {
            return InputStatus::Quit;
        }
        if (colorNumber > 0) {
            PlayerColor& color = player == Cell::PlayerOne
                                     ? colors.playerOne : colors.playerTwo;
            color = options[colorNumber - 1];
        }
    }
}

void RunMenu() {
    Game game;
    Scoreboard scoreboard;
    GameCache cache;
    PlayerColors colors;
    Cell nextFirstPlayer = Cell::PlayerOne;
    bool finished = false;
    while (!finished) {
        const bool useColor = colors.HasColor();
        PrintMenuTop(useColor);
        PrintMainMenu(game, colors);
        const MenuItem choice = ReadMenuChoice(useColor);
        bool isReady = false;
        if (choice == MenuItem::Exit) {
            finished = true;
        } else if (choice == MenuItem::Names) {
            PrintGameTop(useColor);
            finished = ReadNames(game, useColor) == InputStatus::Quit;
        } else if (choice == MenuItem::Scores) {
            PrintGameTop(useColor);
            scoreboard.PrintScores();
            ReadPause(useColor);
        } else if (choice == MenuItem::Colors) {
            finished = ConfigurePlayerColors(game, colors) == InputStatus::Quit;
        } else if (choice == MenuItem::Play) {
            game.ResetGame(nextFirstPlayer);
            isReady = true;
        } else {
            // остался пункт загрузить игру, при пустом слоте партии нет
            isReady = cache.TryReadGame(game);
            if (!isReady) {
                PrintError("Нет сохранённой партии.", useColor);
                ReadPause(useColor);
            }
        }
        if (isReady) {
            const GameEnd end = RunGame(game, scoreboard, cache, colors);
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
