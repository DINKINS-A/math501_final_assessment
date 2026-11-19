#include "onitama_node.h"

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
OnitamaNode* OnitamaNode::select() {

}

OnitamaNode* OnitamaNode::expand() {

}

void OnitamaNode::simulate(BOARD_SQUARE_STATE player_turn) {

}

void OnitamaNode::backPropagate(int reward) {

}

// tree functions
OnitamaNode* OnitamaNode::findHighestRankingChild() {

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

void OnitamaNode::calculateResult() {

}

OnitamaNode* OnitamaNode::resolveUCTSelectionTie(std::vector <OnitamaNode*> select_nodes) const {

}

float OnitamaNode::calculateUCT(OnitamaNode* node) {

}

void OnitamaNode::generatePossibleMoves() {

}