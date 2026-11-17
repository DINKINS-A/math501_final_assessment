#pragma once

/*
GameBoard defines enums and structures for the Onitama
 - BOARD_SQUARE_STATE used for pawns
 - GameBoard to represent a 5x5 game board
 - GameAction to represent an action taken by a player (i.e. P1 moves pawn to row 1, col 2)

*/

#include <vector>
#include <unordered_map>

// define enum's and structs used in the game

// BOARD_SQUARE_STATE used for markers
enum BOARD_SQUARE_STATE { UNOCCUPIED, OCCUPIED_BY_P1, OCCUPIED_BY_P2 };

// MOVES used to track all possible moves
enum MOVE { TIGER, CRAB, MONKEY, CRANE, DRAGON, ELEPHANT, MANTIS, BOAR,
             FROG, GOOSE, HORSE, EEL, RABBIT, ROOSTER, OX, COBRA};

struct GameBoard {

private:
    static constexpr size_t BOARD_WIDTH = 5;
    static constexpr size_t BOARD_HEIGHT = 5;

    // maps a human readable move to a set of coordinates representing all of the possible square the pawn could theoretically move to
    std::unordered_map<MOVE, std::vector<std::pair<size_t, size_t>>> m_all_moves = {
        { TIGER, { {0, -2}, {0, 1} } }, { CRAB, { {-2, 0}, {0, -1}, {2, 0} } }, { MONKEY, { {-1, -1}, {1, -1}, {1, 1}, {-1, 1} } }, { CRANE, { {0, -1}, {1, 1}, {-1, 1} } },
        { DRAGON, { {-2, -1}, {2, -1}, {1, 1}, {-1, 1} } }, { ELEPHANT, { {-1, -1}, {1, -1}, {1, 0}, {-1, 0} } }, { MANTIS, { {-1, -1}, {0, 1} , {1, -1} } }, { BOAR, { {-1, 0}, {1, 0}, {0, -1} } },
        { FROG, { {-1, -1}, {-2, 0}, {1, 1} } }, { GOOSE, { {-1, -1}, {1, 1}, {1, 0}, {-1, 0} } }, { HORSE, { {0, 1}, {-1, 0}, {0, -1} } }, { EEL, { {-1, -1}, {-1, 1}, {1, 0} } },
        { RABBIT, { {1, -1}, {2, 0}, {-1, 1} } }, { ROOSTER, { {1, -1}, {-1, 1}, {1, 0}, {-1, 0} } }, { OX, { {0, 1}, {1, 0}, {0, -1} } }, { COBRA, { {1, -1}, {1, 1}, {-1, 0} } }
    };

    std::vector<BOARD_SQUARE_STATE> m_board;

public:
    GameBoard();

    BOARD_SQUARE_STATE GetBoardSquare(size_t row, size_t col) const;
    void SetBoardSquare(size_t row, size_t col, BOARD_SQUARE_STATE state);

};

//GameAction to represent an action taken by a player (i.e. move pawn to row 1, col 2)
struct GameAction {

private:
    size_t m_row;
    size_t m_col;
    BOARD_SQUARE_STATE m_player_move;

public:
    GameAction(size_t row, size_t col, BOARD_SQUARE_STATE player_move);
    GameAction();

    size_t GetRow() const;
    size_t GetCol() const;
    BOARD_SQUARE_STATE GetMove() const;

    bool operator==(const GameAction& rhs) const;

};