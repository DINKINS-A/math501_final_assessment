#include "game_state.h"

GameBoard& GameState::GetGameBoard() const {
    return *m_game_board.get();
}

GameAction GameState::GetGameAction() const {
    return m_action;
}

// Changes state of game
void GameState::SetAndApplyAction(GameAction newAction){
    m_action = newAction;

    //update the board
    m_game_board->SetBoardSquare(newAction.GetRow(), newAction.GetCol(), newAction.GetMove());
}

// status checking
std::vector<MOVE> GameState::GetPossibleMoves(){

}

BOARD_SQUARE_STATE GameState::CheckWin(){

}