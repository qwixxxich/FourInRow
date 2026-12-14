/*
 * партия игры
 *
 * реализация партии: ход, смена очереди, имена игроков
 */

#include "Game.h"

void Game::ResetGame(const Cell firstPlayer) {
    board = Board();
    current = firstPlayer;
    first = firstPlayer;
}

MoveResult Game::ApplyMove(const int32_t column) {
    const int32_t row = board.AddDisc(column, current);
    if (row < 0) {
        return MoveResult::Rejected;
    }
    // победа проверяется раньше ничьей, ведь последний ход может дать линию
    if (board.IsWinningMove(row, column)) {
        return MoveResult::Won;
    }
    if (board.IsFull()) {
        return MoveResult::Drawn;
    }
    // ход переходит к сопернику
    if (current == Cell::PlayerOne) {
        current = Cell::PlayerTwo;
    } else {
        current = Cell::PlayerOne;
    }
    return MoveResult::Continues;
}

void Game::SetPlayerName(const Cell player, const char* name) {
    if (player == Cell::PlayerOne) {
        SetName(name, playerOneName, nameCapacity);
    } else {
        SetName(name, playerTwoName, nameCapacity);
    }
}

const char* Game::GetPlayerName(const Cell player) const {
    if (player == Cell::PlayerOne) {
        return playerOneName;
    }
    return playerTwoName;
}

const Board& Game::GetBoard() const {
    return board;
}

Cell Game::GetCurrentPlayer() const {
    return current;
}

Cell Game::GetFirstPlayer() const {
    return first;
}
