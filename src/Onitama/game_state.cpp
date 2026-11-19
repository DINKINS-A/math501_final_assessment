#include "game_state.h"

GameState::GameState() {
    
}

GameBoard GameState::getGameBoard() const {
    return m_game_board;
}

GameAction GameState::getGameAction() const {
    return m_action;
}

// Changes state of game
void GameState::setAndApplyAction(GameAction newAction){
    m_action = newAction;

    //update the board
    m_game_board.setBoardSquare(newAction.getRow(), newAction.getCol(), newAction.getMove());
}

// status checking
std::vector<MOVE> GameState::getLegalMoves(){

}

BOARD_SQUARE_STATE GameState::checkWin(){

}