#pragma once

#include "game_board.h"
#include <vector>

/*
* GameState class that represents the current state of an Onitama game
*/
class GameState {
private:
    GameBoard m_game_board;
    GameAction m_action;

public:
    GameState();

    GameBoard getGameBoard() const;
    GameAction getGameAction() const;
    void setGameBoard(const GameBoard& board);

    // Changes state of game
    void setAndApplyAction(GameAction newAction);

    // status checking
    std::set<OnitamaMove> getLegalMoves(BOARD_SQUARE_STATE active_player);
    BOARD_SQUARE_STATE checkWin();

    // helper
    std::vector<std::pair<int, int>> mirrorTargetCoordinates(std::vector<std::pair<int, int>> coordinates) const;
};