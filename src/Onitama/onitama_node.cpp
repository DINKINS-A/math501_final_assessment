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

    for (auto branch: m_branches)
        delete branch;
    
    m_branches.clear();
    m_available_moves.clear();
}

void OnitamaNode::setGameState(GameState new_state) {
    m_world_state = new_state;
    generatePossibleMoves();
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
    OnitamaNode* selected_branch = m_branches.back();
    float highest_uct_score = calculateUCT(selected_branch);
    // Find the branch with the highest UCT
    for (auto branch_it = m_branches.begin(); branch_it != m_branches.end(); ++branch_it) {
        float current_child_uct_score = calculateUCT(*branch_it);
        if (current_child_uct_score > highest_uct_score) {
            highest_uct_score = current_child_uct_score;
            selected_branch = *branch_it;
        }
    }

    return selected_branch->select();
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
        size_t random_move = rand() % m_available_moves.size();
        auto set_iterator = m_available_moves.begin();
        std::advance(set_iterator, random_move);

        // create a new child node
        OnitamaNode* child_node = new OnitamaNode();
        child_node->setParent(this);

        // delete the selected move from vector
        // Check if move is empty
        auto move = m_available_moves.extract(set_iterator);

        // flip the marker to the other player
        BOARD_SQUARE_STATE next_turn = getOppositeMove(m_active_player);
        child_node->setActivePlayer(next_turn);

        // create the new world state
        GameState new_world_state;
        //copy the game board
        new_world_state.setGameBoard(this->getGameState().getGameBoard());
        GameAction new_action(move.value(), next_turn);

        // apply the move to the board and set the child's state
        new_world_state.setAndApplyAction(new_action);
        child_node->setGameState(new_world_state);

        // add the newly created node as a child of current node
        m_branches.push_back(child_node);

        // return the new child node, for simulation
        return child_node;
    }
}

/*
 * Simulate - will perform this Simulate step of the MCTS algorithm
 * will play random moves until a end state is found, and set the simulationWinner
 */
void OnitamaNode::simulate(BOARD_SQUARE_STATE starting_turn) {

    // If game state has current winner:
    if (m_world_state.checkWin()) {
        // SET simulation winner
        m_simulation_winner = m_active_player;
        // RETURN
        return;
    }

        // Make copy of Game State
    GameState game_state_copy = m_world_state;
    // Set active player
    m_active_player = starting_turn;

    // WHILE game state NOT has winner:
    while(game_state_copy.checkWin() == NONE){
        //     Get all possible Moves
        std::set<OnitamaMove> possible_moves = game_state_copy.getLegalMoves(m_active_player);
        //     Randomly select one possible move
        size_t selected_move = AIRandom_Global::getInstance()->GetRandomValue(float(possible_moves.size()));
        auto set_iterator = possible_moves.begin();
        std::advance(set_iterator, selected_move);
        //     Apply Move to Game State
        game_state_copy.setAndApplyAction(GameAction(*set_iterator, m_active_player));
        //     Clear possible moves
        //     use CheckWin() see game state has a current winner
        if (game_state_copy.checkWin()) {
            m_simulation_winner = m_active_player;
            return;
        }
        else
            m_active_player = getOppositeMove(m_active_player);
    }
}

void OnitamaNode::backPropagate(int reward) {
    // increment visits
    m_visits++;
    // increment wins
    m_wins += reward == 1 ? 1 : 0;
    // if the node has a parent, call parent->backPropagate with the results
    if (m_parent)
        m_parent->backPropagate(reward);
    // the node will be NULL if the is no parent
}

// tree functions

/*
* findHighestRankingChild will determine which of this node's children has the highest metric 
*/
OnitamaNode* OnitamaNode::findHighestRankingChild() {

    if (m_branches.size() == 0)
        return NULL;
    
    float max_win_rate = 0.f;
    size_t max_child_index = 0;

    for (size_t index = 1; index < m_branches.size(); ++index) {

        float win_rate = float(m_branches[index]->m_wins / m_branches[index]->m_visits);

        if (win_rate > max_win_rate) {
            max_child_index = index;
            max_win_rate = win_rate;
        }

    }

    return m_branches[max_child_index];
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

    BOARD_SQUARE_STATE ai_marker = (BOARD_SQUARE_STATE)AIBlackboard_GlobalOnitama::getInstance()->getValue<int>("AIMarker");
    if (m_simulation_winner == ai_marker)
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
    return node->m_wins / node->m_visits + m_exploration_constant * (sqrt(log(m_visits) / node->m_visits));
}

void OnitamaNode::generatePossibleMoves() {
    // get the legal moves from this wolrd state and asgign that to the availble moves
    //TODO see if you need to use vec container instead of set
    //get the possible moves for the opposite player
    m_available_moves = m_world_state.getLegalMoves(getOppositeMove(m_active_player));
    // if there are no moves, then this is an end state, set to true
    if (m_available_moves.size() == 0) // Should never be true?
        m_is_end_state = true;
    // if someone has one, then this is an end state, set to true
    if (m_world_state.checkWin() != NONE)
        m_is_end_state = true;
}

BOARD_SQUARE_STATE OnitamaNode::getOppositeMove(BOARD_SQUARE_STATE player_marker) const {
    // Flip to the other player
if (player_marker == BOARD_SQUARE_STATE::P1_KING)
{
	return BOARD_SQUARE_STATE::P2_KING;
}
else if (player_marker == BOARD_SQUARE_STATE::P2_KING)
{
	return BOARD_SQUARE_STATE::P1_KING;
}
else
	return BOARD_SQUARE_STATE::NONE;
}