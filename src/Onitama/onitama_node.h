#pragma once

#include <vector>

#include "game_board.h"
#include "game_state.h"

/*
 * OnitamaNode represents a node in a Onitama Monte-Carlo Tree Search tree
 */
class OnitamaNode {

private:
    // MCTS Node data
    int m_wins; // the number of times won
    int m_visits; // the number of time visiited;
    static constexpr float m_exploration_constant = 2.0f; //Exploration parameter

    std::vector<OnitamaNode*> m_branches;
    OnitamaNode *m_parent;
    BOARD_SQUARE_STATE m_simulation_winner;

    // status tracking
    GameState m_world_state; // game state of this node
    bool m_is_end_state; //if the game has resulted in a win
    BOARD_SQUARE_STATE m_active_player; // the player who acted to create this state
    // status
    //Using set to eliminate identical moves
    // represents a container full of moves: from a start coordinate to an end coordinate
    std::set<OnitamaMove> m_available_moves; // unexplored branches

    OnitamaNode* resolveUCTSelectionTie(std::vector <OnitamaNode*> select_nodes) const;
    float calculateUCT(OnitamaNode* node);
    void generatePossibleMoves();

public:
    OnitamaNode();
    ~OnitamaNode();

    // getters and setters
    void setGameState(GameState new_state);
    GameState getGameState() const;
    bool isEndState() const;
    std::vector<OnitamaNode*> getBranches() const;
    int getWins() const;
    int getVisits() const;
    BOARD_SQUARE_STATE getActivePlayer() const;
    void setActivePlayer(BOARD_SQUARE_STATE active_player);
    void setParent(OnitamaNode* parent);
    BOARD_SQUARE_STATE getOppositeMove(BOARD_SQUARE_STATE player_marker) const;

    // MCTS steps
    OnitamaNode* select();
    OnitamaNode* expand();
    void simulate(BOARD_SQUARE_STATE player_turn);
    void backPropagate(int reward);

    // tree functions
    OnitamaNode* findHighestRankingChild();
    void resetNode();
    void calculateResult();
};