#include <algorithm>
#include "game_board.h"
#include "../AI_Framework/Global/AIRandom_Global.h"

std::unordered_map<MOVE_CARD, std::vector<std::pair<int, int>>> GameBoard::all_moves = {
        { TIGER, { {-2, 0}, {1, 0} } }, { CRAB, { {0, -2}, {-1, 0}, {0, 2} } }, { MONKEY, { {-1, -1}, {-1, 1}, {1, 1}, {1, -1} } }, { CRANE, { {-1, 0}, {1, 1}, {1, -1} } },
        { DRAGON, { {-1, -2}, {-1, 2}, {1, 1}, {1, -1} } }, { ELEPHANT, { {-1, -1}, {-1, 1}, {0, 1}, {0, -1} } }, { MANTIS, { {-1, -1}, {1, 0} , {-1, 1} } }, { BOAR, { {0, -1}, {0, 1}, {-1, 0} } },
        { FROG, { {-1, -1}, {0, -2}, {1, 1} } }, { GOOSE, { {-1, -1}, {1, 1}, {0, 1}, {0, -1} } }, { HORSE, { {1, 0}, {0, -1}, {-1, 0} } }, { EEL, { {-1, -1}, {1, -1}, {0, 1} } },
        { RABBIT, { {-1, 1}, {0, 2}, {1, -1} } }, { ROOSTER, { {-1, 1}, {1, -1}, {0, 1}, {0, -1} } }, { OX, { {1, 0}, {0, 1}, {-1, 0} } }, { COBRA, { {-1, 1}, {1, 1}, {0, -1} } }
    };

std::pair<size_t, size_t> GameBoard::m_p1_shrine_location = std::make_pair<size_t, size_t>(0, 2);
std::pair<size_t, size_t> GameBoard::m_p2_shrine_location = std::make_pair<size_t, size_t>(4, 2);



GameBoard::GameBoard() {

    // Initialize the board and keep track of each of the active player's pieces in the black board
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
    
    // Select 5 moves for this game
    std::set<MOVE_CARD> moves = std::set<MOVE_CARD>();
    while (moves.size() < 5) {
        MOVE_CARD selected_move = MOVE_CARD(AIRandom_Global::getInstance()->GetRandomValue(MOVE_COUNT));
        if (!moves.contains(selected_move)) {
            moves.insert(selected_move);

            if (m_p1_moves.size() < 2)
                m_p1_moves.insert(selected_move);
            else if (m_p2_moves.size() < 2)
                m_p2_moves.insert(selected_move);
            else
                m_extra_move = selected_move;
        }
    }
        
}

GameBoard::GameBoard(const GameBoard& copy) : m_p1_moves{copy.m_p1_moves}, m_p2_moves{copy.m_p2_moves},
m_extra_move{copy.m_extra_move}, m_board{copy.m_board} {
}

std::vector<std::pair<int, int>> GameBoard::getActivePlayerPieceCoordinates(BoardSquareState active_player) {
    std::vector<std::pair<int, int>> coordinates;
    for (size_t row = 0; row < BOARD_HEIGHT; ++row)
        for (size_t col = 0; col < BOARD_WIDTH; ++col) {
            BoardSquareState current_square = m_board.at(row * BOARD_HEIGHT + col); //TODO - interference with const qualification
            switch (active_player)
            {
                case P1_KING:
                    if (current_square == P1_KING || current_square == P1_PAWN)
                        coordinates.push_back(std::pair<size_t, size_t>(row, col));
                    break;
                case P2_KING:
                    if (current_square == P2_KING || current_square == P2_PAWN)
                        coordinates.push_back(std::pair<size_t, size_t>(row, col));
                    break;
                default:
                    break;
            }
        }
    return coordinates;
}

BoardSquareState GameBoard::getBoardSquare(size_t row, size_t col) const {
    if (row < 0 || col < 0 || row >= BOARD_HEIGHT || col >= BOARD_WIDTH) return ILLEGAL;
    size_t index = BOARD_HEIGHT * row + col;
    return m_board.at(index);
}

void GameBoard::setBoardSquare(size_t row, size_t col, BoardSquareState state) {
    size_t index = BOARD_HEIGHT * row + col;
    m_board.at(index) = state;
}

std::set<MOVE_CARD> GameBoard::getPlayerOneMoves() const {
    return m_p1_moves;
}

std::set<MOVE_CARD> GameBoard::getPlayerTwoMoves() const {
    return m_p2_moves;
}

void GameBoard::setPlayerOneMoves(std::set<MOVE_CARD> new_moves) {
    m_p1_moves = new_moves;
}

void GameBoard::setPlayerTwoMoves(std::set<MOVE_CARD> new_moves) {
    m_p2_moves = new_moves;
}

std::vector<std::pair<int, int>> GameBoard::getMoveCoordinates(MOVE_CARD move_card) const {
    return all_moves.at(move_card);
}

std::pair<size_t, size_t> GameBoard::getShrineCoordinates(BoardSquareState player) const {
    return player == P1_KING ? m_p1_shrine_location : m_p2_shrine_location;
}

bool GameBoard::isLegalMoveForPlayer(size_t row, size_t col, BoardSquareState active_player) const {
    // check if the target square is outside of the board
    BoardSquareState result_square = getBoardSquare(row, col);
    // check if the piece would land on one of the active player's pieces
    if (result_square != ILLEGAL) {
        switch (active_player)
        {
        case P1_KING:
            return result_square != P1_KING && result_square != P1_PAWN;
        case P2_KING:
            return result_square != P2_KING && result_square != P2_PAWN;
        default:
            break;
        }
    }
    return false;
}

MOVE_CARD GameBoard::getExtraMoveCard() const {
    return m_extra_move;
}

void GameBoard::setExtraMoveCard(MOVE_CARD new_move_card) {
    m_extra_move = new_move_card;
}

std::vector<BoardSquareState> GameBoard::getBoardState() const {
    return m_board;
}

int GameBoard::getPieceCount(BoardSquareState player_marker) const {
    switch (player_marker)
    {
    case P1_KING:
        return std::count(m_board.begin(), m_board.end(), player_marker) + std::count(m_board.begin(), m_board.end(), P1_PAWN);
    case P2_KING:
        return std::count(m_board.begin(), m_board.end(), player_marker) + std::count(m_board.begin(), m_board.end(), P2_PAWN);
    default:
        break;
    }
    return 0;
}

GameAction::GameAction(OnitamaMove move, BoardSquareState player_marker) {
    m_player_marker = player_marker;
    m_move = move;
}

GameAction::GameAction() : m_move{} {
    m_player_marker = NONE;
}

BoardSquareState GameAction::getPlayerMarker() const {
    return m_player_marker;
}

OnitamaMove GameAction::getMove() const {
    return m_move;
}

bool GameAction::operator==(const GameAction& rhs) const {
    return m_player_marker == rhs.m_player_marker &&
           m_move == rhs.m_move;
}

