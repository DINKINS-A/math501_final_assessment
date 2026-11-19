#include "game_board.h"

GameBoard::GameBoard() {

    for (size_t row = 0; row < BOARD_HEIGHT; ++row)
        for (size_t col = 0; col < BOARD_WIDTH; ++col) {
            // set pawns for each player
            if (row == 0)
                if (col == BOARD_WIDTH / 2)
                    m_board.push_back(P1_KING);
                else
                    m_board.push_back(P1_PAWN);
            else if (row == BOARD_HEIGHT - 1)
                if (col == BOARD_WIDTH / 2)
                    m_board.push_back(P2_KING);
                else
                    m_board.push_back(P2_PAWN);
            else
                m_board.push_back(NONE);
        }
        
}

BOARD_SQUARE_STATE GameBoard::getBoardSquare(size_t row, size_t col) const {
    size_t index = BOARD_HEIGHT * row + col;
    return m_board.at(index);
}

void GameBoard::setBoardSquare(size_t row, size_t col, BOARD_SQUARE_STATE state) {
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
    m_player_move = NONE;
}

size_t GameAction::getRow() const {
    return m_row;
}

size_t GameAction::getCol() const {
    return m_col;
}

BOARD_SQUARE_STATE GameAction::getMove() const {
    return m_player_move;
}

bool GameAction::operator==(const GameAction& rhs) const {
    return m_row == rhs.m_row && m_col == rhs.m_col && m_player_move == rhs.m_player_move;
}

