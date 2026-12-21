#pragma once

#include <vector>

#include "game_board.h"
#include "game_state.h"
#include "ai_blackboard_global_onitama.h"

/*
 * OnitamaNode represents a node in a Onitama Monte-Carlo Tree Search tree
 */
class OnitamaNode {

private:
    // MCTS Node data
    float m_wins; // the number of times won
    float m_visits; // the number of time visiited;
    float m_exploration_constant = 2.f;
    float m_sufficiency_threshold = 0.6f;
    bool m_heuristic_enabled = false;
    bool m_sufficiency_threshold_enabled = false;

    AIBlackboard_GlobalOnitama* m_global_blackboard;

    std::vector<OnitamaNode*> m_branches;
    OnitamaNode *m_parent;
    BoardSquareState m_simulation_winner;

    // status tracking
    GameState m_world_state; // game state of this node
    bool m_is_end_state; //if the game has resulted in a win
    BoardSquareState m_active_player; // the player who acted to create this state
    // status
    //Using set to eliminate identical moves
    // represents a container full of moves: from a start coordinate to an end coordinate
    std::vector<OnitamaMove> m_available_moves; // unexplored branches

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
    void setExplorationConstant(float new_value);
    void setSufficiencyThreshold(float new_value);
    void enableHeuristic(bool);
    void enableSufficiencyThreshold(bool);
    BoardSquareState getActivePlayer() const;
    void setActivePlayer(BoardSquareState active_player);
    void setParent(OnitamaNode* parent);
    BoardSquareState getOppositeMove(BoardSquareState player_marker) const;
    BoardSquareState getSimulationWinner() const;

    // MCTS steps
    OnitamaNode* select();
    OnitamaNode* expand();
    void simulate(BoardSquareState starting_turn);
    void backPropagate(int reward);

    // tree functions
    OnitamaNode* findHighestRankingChild();
    void resetNode();
    void calculateResult();
};