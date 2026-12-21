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
    m_global_blackboard = AIBlackboard_GlobalOnitama::getInstance();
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

BoardSquareState OnitamaNode::getActivePlayer() const {
    return m_active_player;
}

void OnitamaNode::setActivePlayer(BoardSquareState active_player) {
    m_active_player = active_player;
}

void OnitamaNode::setParent(OnitamaNode* parent) {
    m_parent = parent;
}

void OnitamaNode::setExplorationConstant(float new_value) {
    m_exploration_constant = new_value;
}

void OnitamaNode::setSufficiencyThreshold(float new_value) {
    m_sufficiency_threshold = new_value;
}

void OnitamaNode::enableHeuristic(bool value) {
    m_heuristic_enabled = value;
}

void OnitamaNode::enableSufficiencyThreshold(bool value) {
    m_sufficiency_threshold_enabled = value;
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
    std::vector<OnitamaNode*> children_with_highest_uct{m_branches.back()};
    float highest_uct_score = calculateUCT(children_with_highest_uct[children_with_highest_uct.size() - 1]);
    // Find the branches with the highest UCT
    for (auto branch_it = m_branches.begin(); branch_it != --m_branches.end(); ++branch_it) {
        float current_child_uct_score = calculateUCT(*branch_it);
        if (current_child_uct_score > highest_uct_score) {
            highest_uct_score = current_child_uct_score;
            children_with_highest_uct.clear();
            children_with_highest_uct.push_back(*branch_it);
        } else if (current_child_uct_score == highest_uct_score) {
            children_with_highest_uct.push_back(*branch_it);
        }
    }

    //TODO: size should always be greater than zero, check this

    return children_with_highest_uct.size() == 1 ? children_with_highest_uct[children_with_highest_uct.size() - 1]->select() : resolveUCTSelectionTie(children_with_highest_uct)->select();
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
        size_t random_move = AIRandom_Global::getInstance()->GetRandomValue(int(m_available_moves.size()));
        // create a new child node
        OnitamaNode* child_node = new OnitamaNode();
        child_node->setParent(this);
        child_node->m_exploration_constant = m_exploration_constant;
        child_node->m_sufficiency_threshold = m_sufficiency_threshold;

        // delete the selected move from vector
        // Check if move is empty
        OnitamaMove move = m_available_moves.at(random_move);
        m_available_moves.erase(m_available_moves.begin() + random_move);

        // flip the marker to the other player
        BoardSquareState next_turn = getOppositeMove(m_active_player);
        child_node->setActivePlayer(next_turn);

        // create the new world state
        GameState new_world_state;
        //copy the game board
        new_world_state.setGameBoard(this->getGameState().getGameBoard());
        GameAction new_action(move, next_turn);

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
void OnitamaNode::simulate(BoardSquareState starting_turn) {

    // If game state has current winner:
    if (m_world_state.checkWin() != NONE) {
        // SET simulation winner
        m_simulation_winner = m_world_state.checkWin();
        // RETURN
        return;
    }

        // Make copy of Game State
    GameState game_state_copy = m_world_state;
    
    // Set active player
    BoardSquareState active_player = starting_turn;

    // WHILE game state NOT has winner:
    while(game_state_copy.checkWin() == NONE){
        //     Get all possible Moves
        std::vector<OnitamaMove> possible_moves = game_state_copy.getLegalMoves(active_player);
        //     Randomly select one possible move
        if (possible_moves.size() > 0) {
            size_t selected_move = AIRandom_Global::getInstance()->GetRandomValue(int(possible_moves.size()));
            auto set_iterator = possible_moves.begin();
            std::advance(set_iterator, selected_move);
            //     Apply Move to Game State
            game_state_copy.setAndApplyAction(GameAction(*set_iterator, active_player));
        } else {
            // make the active player pass the turn
            game_state_copy.setAndApplyAction(GameAction(OnitamaMove(), active_player));
        }
        //     Clear possible moves
        //     use CheckWin() see game state has a current winner
        if (game_state_copy.checkWin() != NONE) {
            m_simulation_winner = active_player;
            return;
        }
        else
            active_player = getOppositeMove(active_player);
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

    if (m_branches.empty())
        return NULL;

    BoardSquareState _ai_marker = (BoardSquareState)AIBlackboard_GlobalOnitama::getInstance()->getValue<int>("AIMarker");
    for (auto& child: m_branches)
        if (child->m_simulation_winner == _ai_marker && child->isEndState())  {
            m_global_blackboard->editValue<bool>("CanWinNextTurn", true);
            if (m_heuristic_enabled)
                return child;
            else
                break;
        }
    
    size_t max_child_index = m_branches.size() - 1;
    float max_win_rate = m_branches[max_child_index]->m_wins / m_branches[max_child_index]->m_visits;

    for (size_t index = 0; index < m_branches.size() - 1; ++index) {

        float win_rate = m_branches[index]->m_wins / m_branches[index]->m_visits;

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

    BoardSquareState ai_marker = (BoardSquareState)AIBlackboard_GlobalOnitama::getInstance()->getValue<int>("AIMarker");
    if (m_simulation_winner == ai_marker)
        backPropagate(1);
    else
        backPropagate(-1);
}

OnitamaNode* OnitamaNode::resolveUCTSelectionTie(std::vector <OnitamaNode*> select_nodes) const {
    //TODO review this
    return select_nodes[size_t(AIRandom_Global::getInstance()->GetRandomValue(int(select_nodes.size())))];
}

/*
* Calculate the Upper Confidence Bounds for a child of 'this' node
*/
float OnitamaNode::calculateUCT(OnitamaNode* node) {
    float expected_return = node->m_wins / node->m_visits;
    // Traditional MCTS
     if (!m_sufficiency_threshold_enabled)
        return expected_return + (m_exploration_constant * (sqrt(log(m_visits) / node->m_visits)));
    // MCTS w/ ST
    return expected_return > m_sufficiency_threshold ?
        expected_return :
        expected_return + (m_exploration_constant * (sqrt(log(m_visits) / node->m_visits)));
}

void OnitamaNode::generatePossibleMoves() {
    // get the legal moves from this wolrd state and asgign that to the availble moves
    //TODO see if you need to use vec container instead of set
    //get the possible moves for the opposite player
    m_available_moves = m_world_state.getLegalMoves(getOppositeMove(m_active_player));
    // if there are no moves, then this player must pass the turn
    if (m_available_moves.size() == 0)
        m_available_moves.push_back(OnitamaMove());
    // if someone has one, then this is an end state, set to true
    if (m_world_state.checkWin() != NONE)
        m_is_end_state = true;
}

BoardSquareState OnitamaNode::getOppositeMove(BoardSquareState player_marker) const {
    // Flip to the other player
if (player_marker == BoardSquareState::P1_KING)
{
	return BoardSquareState::P2_KING;
}
else if (player_marker == BoardSquareState::P2_KING)
{
	return BoardSquareState::P1_KING;
}
else
	return BoardSquareState::NONE;
}

BoardSquareState OnitamaNode::getSimulationWinner() const {
    return m_simulation_winner;
}