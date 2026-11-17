#pragma once

#include "game_board.h"
#include <vector>
#include <memory>

/*
* GameState class that represents the current state of an Onitama game
*/
class GameState {
private:
    std::unique_ptr<GameBoard> m_game_board;
    GameAction m_action;

public:

    GameBoard& GetGameBoard() const;
    GameAction GetGameAction() const;

    // Changes state of game
    void SetAndApplyAction(GameAction newAction);

    // status checking
    std::vector<MOVE> GetPossibleMoves();
    BOARD_SQUARE_STATE CheckWin();

};