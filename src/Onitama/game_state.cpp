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
    m_game_board.setBoardSquare(newAction.getRow(), newAction.getCol(), newAction.getPlayerMarker());
}

// status checking
std::set<MOVE> GameState::getLegalMoves(BOARD_SQUARE_STATE active_player){
    std::set<MOVE> legal_moves = std::set<MOVE>();
    std::vector<MOVE> active_player_moves = active_player == P1_KING ? m_game_board.getPlayerOneMoves() : m_game_board.getPlayerTwoMoves();
    std::vector<std::pair<size_t, size_t>> active_player_piece_coordinates = m_game_board.getActivePlayerPieceCoordinates(active_player);
    // for each of the two moves in the active player's move pool
        for (auto& move: active_player_moves) {
        // for each target square of the move
            bool legal = false;
            for (std::pair<size_t, size_t>& target_coordinate: m_game_board.getMoveCoordinates(move)) {
                if (legal_moves.contains(move)) break;
                // for each of the active player's pieces
                for (std::pair<size_t, size_t>& piece_coordinate: active_player_piece_coordinates) {
                    // get the legality of the move
                    legal = m_game_board.isLegalMoveForPlayer(piece_coordinate.first + target_coordinate.first,
                                                             piece_coordinate.second + target_coordinate.second,
                                                             active_player);
                    // add it to the set of legal moves if its legal
                    if (legal) {
                        legal_moves.insert(move);
                        break;
                    }
                    
                }
            }
            
        }

    return legal_moves;
}

BOARD_SQUARE_STATE GameState::checkWin(){
    // Way of the stone - One king on the board
    std::vector<BOARD_SQUARE_STATE> kings = {};
    for (size_t row = 0; row < m_game_board.BOARD_HEIGHT; ++row)
        for (size_t col = 0; col < m_game_board.BOARD_WIDTH; ++col) {
            BOARD_SQUARE_STATE square = m_game_board.getBoardSquare(row, col);
            if (square == P1_KING || square == P2_KING)
                kings.push_back(square);
        }
            
    if (kings.size() < 2)
        // find which king
        switch (kings.at(kings.size() - 1)) {
            case P1_KING:
                return P1_KING;
            case P2_KING:
                return P2_KING;
            default:
                return NONE;
        }
    

    // Way of the stream - p1 king on p2 shrine || p2 kin on p1 shrine
    return NONE;
}