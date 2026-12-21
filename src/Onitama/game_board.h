#pragma once

/*
GameBoard defines enums and structures for the Onitama
 - BoardSquareState used for pawns
 - GameBoard to represent a 5x5 game board
 - GameAction to represent an action taken by a player (i.e. P1 moves pawn to row 1, col 2)

*/

#include <vector>
#include <unordered_map>
#include <set>

#include "onitama_move.h"

// define enum's and structs used in the game

// BoardSquareState used for markers
enum BoardSquareState { ILLEGAL, NONE, P1_PAWN, P2_PAWN, P1_KING, P2_KING };

struct GameBoard {

private:

    // maps a human readable move to a set of coordinates representing all of the possible square the pawn could theoretically move to
    static std::unordered_map<MOVE_CARD, std::vector<std::pair<int, int>>> all_moves;

    static std::pair<size_t, size_t> m_p1_shrine_location;
    static std::pair<size_t, size_t> m_p2_shrine_location;

    // The two moves available to player 1
    std::set<MOVE_CARD> m_p1_moves;
    // The two moves available to player 2
    std::set<MOVE_CARD> m_p2_moves;
    // The extra move in the move pool
    MOVE_CARD m_extra_move;

    std::vector<BoardSquareState> m_board;

public:
    static constexpr size_t BOARD_WIDTH = 5;
    static constexpr size_t BOARD_HEIGHT = 5;
    static constexpr int MOVE_COUNT = 16;

    GameBoard();
    GameBoard(const GameBoard& copy);

    std::vector<std::pair<int, int>> getActivePlayerPieceCoordinates(BoardSquareState active_player);
    BoardSquareState getBoardSquare(size_t row, size_t col) const;
    void setBoardSquare(size_t row, size_t col, BoardSquareState state);
    std::set<MOVE_CARD> getPlayerOneMoves() const;
    std::set<MOVE_CARD> getPlayerTwoMoves() const;
    void setPlayerOneMoves(std::set<MOVE_CARD> new_moves);
    void setPlayerTwoMoves(std::set<MOVE_CARD> new_moves);
    MOVE_CARD getExtraMoveCard() const;
    std::vector<BoardSquareState> getBoardState() const;
    void setExtraMoveCard(MOVE_CARD new_move_card);
    std::vector<std::pair<int, int>> getMoveCoordinates(MOVE_CARD move_card) const;
    std::pair<size_t, size_t> getShrineCoordinates(BoardSquareState player) const;
    bool isLegalMoveForPlayer(size_t row, size_t col, BoardSquareState active_player) const;
    int getPieceCount(BoardSquareState player_marker) const;

};

//GameAction to represent an action taken by a player (i.e. move pawn to row 1, col 2)
struct GameAction {

private:
    BoardSquareState m_player_marker;
    OnitamaMove m_move;

public:
    GameAction(OnitamaMove move, BoardSquareState player_marker);
    GameAction();


    BoardSquareState getPlayerMarker() const;
    OnitamaMove getMove() const;

    bool operator==(const GameAction& rhs) const;

};