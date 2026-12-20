#include "game_state.h"

GameState::GameState() {
    
}

GameBoard GameState::getGameBoard() const {
    return m_game_board;
}

GameAction GameState::getGameAction() const {
    return m_action;
}

void GameState::setGameBoard(const GameBoard& board) {
    m_game_board = board;
}

// Changes state of game
void GameState::setAndApplyAction(GameAction newAction){

    m_action = newAction;

    // get a pointer to the move the player just used so we can remove it 
    std::set<MOVE_CARD>::iterator move_card_iterator;

    BoardSquareState active_player = newAction.getPlayerMarker();
    // check which player made this move and get their set of moves
    std::set<MOVE_CARD> active_player_moves = active_player == P1_KING ? m_game_board.getPlayerOneMoves() : m_game_board.getPlayerTwoMoves();
    // get the extra move card
    MOVE_CARD extra_card = m_game_board.getExtraMoveCard();
    // get the played moved from the newAction
    OnitamaMove move = newAction.getMove();

    // Check if the move is valid
    // if valid, then pass the turn after randomly discarding a move card
    if  (move.getMoveCard() != INVALID) {
        // update the board if the player did not pass
        BoardSquareState piece_to_move = m_game_board.getBoardSquare(newAction.getMove().getStartingCoordinate().first, newAction.getMove().getStartingCoordinate().second);
        m_game_board.setBoardSquare(newAction.getMove().getEndingCoordinate().first, newAction.getMove().getEndingCoordinate().second, piece_to_move);
        m_game_board.setBoardSquare(newAction.getMove().getStartingCoordinate().first, newAction.getMove().getStartingCoordinate().second, NONE);
        
        move_card_iterator = active_player_moves.find(move.getMoveCard());
    } else {
        size_t random_move = AIRandom_Global::getInstance()->GetRandomValue(2);
        move_card_iterator = active_player_moves.begin();
        std::advance(move_card_iterator, random_move);
    }
    // update the moves
    // swap the selected move with the extra move
    m_game_board.setExtraMoveCard(*move_card_iterator);
    active_player_moves.erase(move_card_iterator);
    active_player_moves.insert(extra_card);
    
    if (active_player == P1_KING)
        m_game_board.setPlayerOneMoves(active_player_moves);
    else
        m_game_board.setPlayerTwoMoves(active_player_moves);
}

// status checking
std::vector<OnitamaMove> GameState::getLegalMoves(BoardSquareState active_player){
    std::vector<OnitamaMove> legal_moves{};
    std::set<MOVE_CARD> active_player_moves = active_player == P1_KING ? m_game_board.getPlayerOneMoves() : m_game_board.getPlayerTwoMoves();
    std::vector<std::pair<int, int>> active_player_piece_coordinates = m_game_board.getActivePlayerPieceCoordinates(active_player);
    // for each of the two moves in the active player's move pool
        for (auto& move: active_player_moves) {
        // for each target square of the move
            bool legal = false;
            for (std::pair<int, int>& piece_coordinate: active_player_piece_coordinates) {
                // for each of the active player's pieces
                // need to mirror the target coordinate for p1
                std::vector<std::pair<int, int>> target_coordinates = active_player == P1_KING ? mirrorTargetCoordinates(m_game_board.getMoveCoordinates(move)) : m_game_board.getMoveCoordinates(move);
                for (std::pair<int, int>& target_coordinate: target_coordinates) {
                    std::pair<int, int> end_coordinate {piece_coordinate.first + target_coordinate.first,
                                                        piece_coordinate.second + target_coordinate.second};
                    // get the legality of the move
                    legal = m_game_board.isLegalMoveForPlayer(end_coordinate.first,
                                                             end_coordinate.second,
                                                             active_player);
                    // add it to the set of legal moves if its legal
                    if (legal) {
                        legal_moves.push_back(OnitamaMove(piece_coordinate, end_coordinate, move));
                    }
                    
                }
            }
            
        }

    return legal_moves;
}

BoardSquareState GameState::checkWin(){
    // Way of the stone - One king on the board
    int king_count = 2;
    BoardSquareState king = NONE;
    for (size_t row = 0; row < m_game_board.BOARD_HEIGHT; ++row)
        for (size_t col = 0; col < m_game_board.BOARD_WIDTH; ++col) {
            BoardSquareState square = m_game_board.getBoardSquare(row, col);
            if (square == P1_KING) {
                king = square;
                king_count--;
                // Way of the stream - p1 king on p2 shrine
                auto p2_shrine_location = m_game_board.getShrineCoordinates(P2_KING);
                if (p2_shrine_location.first == row && p2_shrine_location.second == col)
                    return P1_KING;
            } else if (square == P2_KING) {
                king = square;
                king_count--;
                // Way of the stream - p2 king on p1 shrine
                auto p1_shrine_location = m_game_board.getShrineCoordinates(P1_KING);
                if (p1_shrine_location.first == row && p1_shrine_location.second == col)
                    return P2_KING;
            }
        }
    
    // Way of the stone - One of the kings has been taken
    return king_count == 1 ? king : NONE;
}

std::vector<std::pair<int, int>> GameState::mirrorTargetCoordinates(std::vector<std::pair<int, int>> coordinates) const {
    for (auto& coord: coordinates) {
        coord.first *= -1;
        coord.second *= -1;
    }
    return coordinates;
}