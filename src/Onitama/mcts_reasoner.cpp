#include "mcts_reasoner.h"
#include <iostream>

bool MCTS_Reasoner::Init(std::string _id, AIBrainBlackboardBase& _context) {
    actorBlackboard = &_context;
    reasonerID = _id;
    m_global_blackboard = AIBlackboard_GlobalOnitama::getInstance();
    return true;
}

void MCTS_Reasoner::Think() {
    // create a new MCTS OnitamaNode which will be used to create the tree
    m_root_node = new OnitamaNode();

    //update blackboard for status tracking
    GameState _main_state = m_global_blackboard->getValue<GameState>("GameState");
    BOARD_SQUARE_STATE _player_marker = (BOARD_SQUARE_STATE)m_global_blackboard->getValue<int>("PlayerMarker");
    //BOARD_SQUARE_STATE
}