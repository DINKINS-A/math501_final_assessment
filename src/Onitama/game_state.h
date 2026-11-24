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

    // Changes state of game
    void setAndApplyAction(GameAction newAction);

    // status checking
    std::set<MOVE> getLegalMoves(BOARD_SQUARE_STATE active_player);
    BOARD_SQUARE_STATE checkWin();

};