#include "onitama_node.h"
#include "game_board.h"
#include "ai_blackboard_global_onitama.h"
#include "../AI_Framework/Global/AIRandom_Global.h"


OnitamaNode::OnitamaNode() {
    m_is_end_state = false;
    m_wins = 0;
    m_visits = 0;
    m_parent = nullptr;
    m_active_player = NONE;
    m_simulation_winner = NONE;
}

OnitamaNode::~OnitamaNode() {
    if (m_parent) {
        m_parent = nullptr;
    }
}

void OnitamaNode::setGameState(GameState new_state) {
    m_world_state = new_state;
}

GameState OnitamaNode::getGameState() const {
    return m_world_state;
}

bool OnitamaNode::isEndState() const {
    return m_is_end_state;
}

std::vector<OnitamaNode*> OnitamaNode::getBranches() const {
    return m_branches;
}

int OnitamaNode::getWins() const {
    return m_wins;
}

int OnitamaNode::getVisits() const {
    return m_visits;
}

BOARD_SQUARE_STATE OnitamaNode::getActivePlayer() const {
    return m_active_player;
}

void OnitamaNode::setActivePlayer(BOARD_SQUARE_STATE active_player) {
    m_active_player = active_player;
}

void OnitamaNode::setParent(OnitamaNode* parent) {
    m_parent = parent;
}

// MCTS steps

/*
 * Select - will perform the Select step of the MCTS algorithm
 * will select down a path according to the selection policy until a leaf is found
*/
OnitamaNode* OnitamaNode::select() {
    if (m_available_moves.size() > 0) {
        // still unexplored branches, explore
        return this;
    } else if (m_is_end_state) {
        // leaf node, return and will be handled by Reasoner
        return this;
    }

    // UCT based selection
    // Assume the branch with the hightest UCT is at the end of the list
    // Find the branch with the highest UCT
    OnitamaNode* seleceted_branch = m_branches[m_branches.size() - 1];


    return seleceted_branch->select();
}

/*
 * Expand - will perform the Expansion step of the MCTS algorithm
 * will add a new node by randomly selecting from all possible moves
*/
OnitamaNode* OnitamaNode::expand() {
    // Can't expand if this node represents and end state
    if (m_is_end_state) {
        return NULL;
    } else {
        // pick a random move from the legal unexplored ones

        // delete the selected move from vector

        // flip the marker to the other player

        // create the new world state

        // apply the move to the board and set the child's state

        // add the newly created node as a child of current node

        // return the new child node
        OnitamaNode* child_node = new OnitamaNode();
        child_node->setParent(this);
        m_branches.push_back(child_node);
        return child_node;
    }
}

/*
 * Simulate - will perform this Simulate step of the MCTS algorithm
 * will play random moves until a end state is found, and set the simulationWinner
 */
void OnitamaNode::simulate(BOARD_SQUARE_STATE player_turn) {
    if (AIRandom_Global::getInstance()->GetRandom01() >= 0.5f)
        m_simulation_winner = P1_KING;
    else
        m_simulation_winner = P2_KING;

    // Make copy of Game State
    // Set active player
    // If game state has current winner:
    //     SET simulation winner
    //     RETURN

    // WHILE game state NOT has winner:
    //     Get all possible Moves
    //     Randomly select one possible move
    //     Apply Move to Game State
    //     Clear possible moves
    //     use CheckWin() see game state has a current winner
    //     IF game state has current winner:
    //         SET simulation_winner
    //     RETURN
    //     ELSE
    //         Set active plyaer for next turn
}

void OnitamaNode::backPropagate(int reward) {
    // increment visits

    // increment wins

    // if the node has a parent, call parent->backPropagate with the results
    // the node will be NULL if the is no parent
}

// tree functions

/*
* findHighestRankingChild will determine which of this node's children has the highest metric 
*/
OnitamaNode* OnitamaNode::findHighestRankingChild() {
    if (m_branches.size() > 0)
        return m_branches[m_branches.size() - 1];
    return NULL;
}

/*
 * resetNode will return the node to its default values
 */
void OnitamaNode::resetNode() {
    m_branches.clear();
    m_wins = 0;
    m_visits =0;
    m_available_moves.clear();
}

/*
* calculateResult will determine if the AI won or lost, and trigger the back propagation
*/
void OnitamaNode::calculateResult() {
    // Get the ai's marker

    // IF ai won the simulation
    //    CALL backPropagate with reward = 1

    // 0 if NONE
    // -1 if player

    //TODO replace this
    if (AIRandom_Global::getInstance()->GetRandom01() <= 0.5)
        backPropagate(1);
    else
        backPropagate(-1);
}

OnitamaNode* OnitamaNode::resolveUCTSelectionTie(std::vector <OnitamaNode*> select_nodes) const {
    //TODO review this
    return select_nodes[size_t(AIRandom_Global::getInstance()->GetRandomValue((select_nodes.size() - 1.0f)))];
}

/*
* Calculate the Upper Confidence Bounds for a child of 'this' node
*/
float OnitamaNode::calculateUCT(OnitamaNode* node) {
    //TODO change this to use correct formula
    return AIRandom_Global::getInstance()->GetRandom01();
}

void OnitamaNode::generatePossibleMoves() {
    // get the legal moves from this wolrd state and asgign that to the availble moves
    //TODO see if you need to use vec container instead of set
    m_available_moves = m_world_state.getLegalMoves(m_active_player);
    // if there are no moves, then this is an end state, set to true
    if (m_available_moves.size() == 0) // Should never be true?
        m_is_end_state = true;
    // if someone has one, then this is an end state, set to true
    if (m_world_state.checkWin() != NONE)
        m_is_end_state = true;
}