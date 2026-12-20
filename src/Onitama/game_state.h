#pragma once

#include "game_board.h"
#include "../AI_Framework/Global/AIRandom_Global.h"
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
    std::vector<OnitamaMove> getLegalMoves(BoardSquareState active_player);
    BoardSquareState checkWin();

    // helper
    std::vector<std::pair<int, int>> mirrorTargetCoordinates(std::vector<std::pair<int, int>> coordinates) const;
};