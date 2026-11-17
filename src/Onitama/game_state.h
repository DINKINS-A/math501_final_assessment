#pragma once

#include "game_board.h"
#include <vector>

/*
* GameState class that represents the current state of an Onitama game
*/
class GameState {
private:
    GameBoard m_board;
    GameAction m_action;

public:

    GameBoard& GetGameBoard() const;
    GameAction& GetGameAction() const;

    // Changes state of game
    void SetAndApplyAction(GameAction newAction);

    // status checking
    std::vector<std::pair<int, int>> GetPossibleMoves();
    BOARD_SQUARE_STATE CheckWin();
    GameAction CheckPlayerCouldWinOnNextTurn();

};