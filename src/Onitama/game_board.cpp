#include "game_board.h"
#include "../AI_Framework/Global/AIRandom_Global.h"

std::unordered_map<MOVE, std::vector<std::pair<size_t, size_t>>> GameBoard::all_moves = {
        { TIGER, { {0, -2}, {0, 1} } }, { CRAB, { {-2, 0}, {0, -1}, {2, 0} } }, { MONKEY, { {-1, -1}, {1, -1}, {1, 1}, {-1, 1} } }, { CRANE, { {0, -1}, {1, 1}, {-1, 1} } },
        { DRAGON, { {-2, -1}, {2, -1}, {1, 1}, {-1, 1} } }, { ELEPHANT, { {-1, -1}, {1, -1}, {1, 0}, {-1, 0} } }, { MANTIS, { {-1, -1}, {0, 1} , {1, -1} } }, { BOAR, { {-1, 0}, {1, 0}, {0, -1} } },
        { FROG, { {-1, -1}, {-2, 0}, {1, 1} } }, { GOOSE, { {-1, -1}, {1, 1}, {1, 0}, {-1, 0} } }, { HORSE, { {0, 1}, {-1, 0}, {0, -1} } }, { EEL, { {-1, -1}, {-1, 1}, {1, 0} } },
        { RABBIT, { {1, -1}, {2, 0}, {-1, 1} } }, { ROOSTER, { {1, -1}, {-1, 1}, {1, 0}, {-1, 0} } }, { OX, { {0, 1}, {1, 0}, {0, -1} } }, { COBRA, { {1, -1}, {1, 1}, {-1, 0} } }
    };

std::pair<size_t, size_t> GameBoard::m_p1_shrine_location = std::make_pair<size_t, size_t>(0, 2);
std::pair<size_t, size_t> GameBoard::m_p2_shrine_location = std::make_pair<size_t, size_t>(4, 2);

std::set<MOVE> GameBoard::m_moves = std::set<MOVE>();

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
    while (m_moves.size() < 5) {
        MOVE selected_move = MOVE(AIRandom_Global::getInstance()->GetRandomValue((float)MOVE_COUNT));
        if (!m_moves.contains(selected_move))
            m_moves.insert(selected_move);

        if (m_p1_moves.size() < 2)
            m_p1_moves.push_back(selected_move);
        else if (m_p2_moves.size() < 2)
            m_p2_moves.push_back(selected_move);
        else
            m_extra_move = selected_move;
    }
        
}

GameBoard::GameBoard(const GameBoard& copy) : m_p1_moves{copy.m_p1_moves}, m_p2_moves{copy.m_p2_moves},
m_extra_move{copy.m_extra_move}, m_board{copy.m_board} {
}

std::vector<std::pair<size_t, size_t>> GameBoard::getActivePlayerPieceCoordinates(BOARD_SQUARE_STATE active_player) {
    std::vector<std::pair<size_t, size_t>> coordinates;
    for (size_t row = 0; row < BOARD_HEIGHT; ++row)
        for (size_t col = 0; col < BOARD_WIDTH; ++col) {
            BOARD_SQUARE_STATE current_square = m_board.at(row * BOARD_HEIGHT + col); //TODO - interference with const qualification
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

BOARD_SQUARE_STATE GameBoard::getBoardSquare(size_t row, size_t col) const {
    if (row < 0 || col < 0 || row >= BOARD_HEIGHT || col >= BOARD_WIDTH) return ILLEGAL;
    size_t index = BOARD_HEIGHT * row + col;
    return m_board.at(index);
}

void GameBoard::setBoardSquare(size_t row, size_t col, BOARD_SQUARE_STATE state) {
    size_t index = BOARD_HEIGHT * row + col;
    m_board.at(index) = state;
}

std::set<MOVE> GameBoard::getMoves() const {
    return m_moves;
}

std::vector<MOVE> GameBoard::getPlayerOneMoves() const {
    return m_p1_moves;
}

std::vector<MOVE> GameBoard::getPlayerTwoMoves() const {
    return m_p2_moves;
}

std::vector<std::pair<size_t, size_t>> GameBoard::getMoveCoordinates(MOVE move) const {
    return all_moves.at(move);
}

bool GameBoard::isLegalMoveForPlayer(size_t row, size_t col, BOARD_SQUARE_STATE active_player) const {
    // check if the target square is outside of the board
    BOARD_SQUARE_STATE result_square = getBoardSquare(row, col);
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

GameAction::GameAction(size_t row, size_t col, BOARD_SQUARE_STATE player_marker, int move) {
    m_row = row;
    m_col = col;
    m_player_marker = player_marker;
    m_move = MOVE(move);
}

GameAction::GameAction() {
    m_row = 0;
    m_col = 0;
    m_player_marker = NONE;
    m_move = MOVE::TIGER; // Might need to create an 'unitialized' move state
}

size_t GameAction::getRow() const {
    return m_row;
}

size_t GameAction::getCol() const {
    return m_col;
}

MOVE GameAction::getMove() const {
    return m_move;
}

BOARD_SQUARE_STATE GameAction::getPlayerMarker() const {
    return m_player_marker;
}

bool GameAction::operator==(const GameAction& rhs) const {
    return m_row == rhs.m_row && m_col == rhs.m_col &&
           m_player_marker == rhs.m_player_marker &&
           m_move == rhs.m_move;
}

