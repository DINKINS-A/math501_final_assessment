#include "game_board.h"

GameBoard::GameBoard() {
    for (size_t index = 0; index < BOARD_WIDTH * BOARD_HEIGHT; ++index)
        m_board.push_back(UNOCCUPIED);
}

BOARD_SQUARE_STATE GameBoard::GetBoardSquare(size_t row, size_t col) const {
    size_t index = BOARD_HEIGHT * row + col;
    return m_board.at(index);
}

void GameBoard::SetBoardSquare(size_t row, size_t col, BOARD_SQUARE_STATE state) {
    size_t index = BOARD_HEIGHT * row + col;
    m_board.at(index) = state;
}

GameAction::GameAction(size_t row, size_t col, BOARD_SQUARE_STATE player_move) {
    m_row = row;
    m_col = col;
    m_player_move = player_move;
}

GameAction::GameAction() {
    m_row = 0;
    m_col = 0;
    m_player_move = UNOCCUPIED;
}

size_t GameAction::GetRow() const {
    return m_row;
}

size_t GameAction::GetCol() const {
    return m_col;
}

BOARD_SQUARE_STATE GameAction::GetMove() const {
    return m_player_move;
}

bool GameAction::operator==(const GameAction& rhs) const {
    return m_row == rhs.m_row && m_col == rhs.m_col && m_player_move == rhs.m_player_move;
}

