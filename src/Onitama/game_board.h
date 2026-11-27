#pragma once

/*
GameBoard defines enums and structures for the Onitama
 - BOARD_SQUARE_STATE used for pawns
 - GameBoard to represent a 5x5 game board
 - GameAction to represent an action taken by a player (i.e. P1 moves pawn to row 1, col 2)

*/

#include <vector>
#include <unordered_map>
#include <set>

// define enum's and structs used in the game

// BOARD_SQUARE_STATE used for markers
enum BOARD_SQUARE_STATE { ILLEGAL = -1, NONE, P1_PAWN, P2_PAWN, P1_KING, P2_KING };

// MOVES used to track all possible moves
enum MOVE { TIGER, CRAB, MONKEY, CRANE, DRAGON, ELEPHANT, MANTIS, BOAR,
             FROG, GOOSE, HORSE, EEL, RABBIT, ROOSTER, OX, COBRA};

struct GameBoard {

private:

    // maps a human readable move to a set of coordinates representing all of the possible square the pawn could theoretically move to
    static std::unordered_map<MOVE, std::vector<std::pair<size_t, size_t>>> all_moves;

    static std::pair<size_t, size_t> m_p1_shrine_location;
    static std::pair<size_t, size_t> m_p2_shrine_location;

    // The 5 moves selected for the current game
    static std::set<MOVE> m_moves;

    // The two moves available to player 1
    std::vector<MOVE> m_p1_moves;
    // The two moves available to player 2
    std::vector<MOVE> m_p2_moves;
    // The extra move in the move pool
    MOVE m_extra_move;

    std::vector<BOARD_SQUARE_STATE> m_board;

public:
    static constexpr size_t BOARD_WIDTH = 5;
    static constexpr size_t BOARD_HEIGHT = 5;
    static constexpr size_t MOVE_COUNT = 16;

    GameBoard();
    GameBoard(const GameBoard& copy);

    std::vector<std::pair<size_t, size_t>> getActivePlayerPieceCoordinates(BOARD_SQUARE_STATE active_player);
    BOARD_SQUARE_STATE getBoardSquare(size_t row, size_t col) const;
    void setBoardSquare(size_t row, size_t col, BOARD_SQUARE_STATE state);
    std::set<MOVE> getMoves() const;
    std::vector<MOVE> getPlayerOneMoves() const;
    std::vector<MOVE> getPlayerTwoMoves() const;
    std::vector<std::pair<size_t, size_t>> getMoveCoordinates(MOVE move) const;
    bool isLegalMoveForPlayer(size_t row, size_t col, BOARD_SQUARE_STATE active_player) const;

};

//GameAction to represent an action taken by a player (i.e. move pawn to row 1, col 2)
struct GameAction {

private:
    size_t m_row;
    size_t m_col;
    BOARD_SQUARE_STATE m_player_marker;
    MOVE m_move;

public:
    GameAction(size_t row, size_t col, BOARD_SQUARE_STATE player_marker, int move);
    GameAction();

    size_t getRow() const;
    size_t getCol() const;
    BOARD_SQUARE_STATE getPlayerMarker() const;
    MOVE getMove() const;

    bool operator==(const GameAction& rhs) const;

};