#include "game_board.h"

GameBoard::GameBoard() {
    for (size_t index = 0; index < BOARD_WIDTH * BOARD_HEIGHT; ++index)
        m_board.push_back(UNOCCUPIED);
}

BOARD_SQUARE_STATE GameBoard::GetBoardSquare(int row, int col) const {
    size_t index = BOARD_HEIGHT * row + col;
    return m_board.at(index);
}

void GameBoard::SetBoardSquare(int row, int col, BOARD_SQUARE_STATE state) {
    size_t index = BOARD_HEIGHT * row + col;
    m_board.at(index) = state;
}

