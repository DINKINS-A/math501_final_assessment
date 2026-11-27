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
    BOARD_SQUARE_STATE _ai_marker = (BOARD_SQUARE_STATE)m_global_blackboard->getValue<int>("AIMarker");
    int _max_runs = m_global_blackboard->getValue<int>("MaxRuns");

    // set the active player and the current main game state
    m_root_node->setActivePlayer(_player_marker);
    m_root_node->setGameState(_main_state);

    // variable to track the number of iterations
    // configure this to allow mcts algorithm to run for longer
    int run_count = 0;

    // Apply the MCTS algorithm to determine the AI's next move
    // - will run for maximum of MAX_RUNS iterations
    do {
        // Select - choose a node that will be expanded
        OnitamaNode* selected_node = m_root_node->select();

        // Expand - expand the tree from this node
        OnitamaNode* expanded_node = selected_node->expand();

        // expanded_node will be NULL if it's a leaf node and simulation is not possible
        if (expanded_node != NULL) {
            // Simulate - Simulate to an end point, starting with ai_marker turn.
            expanded_node->simulate(_ai_marker);

            // calcResult will trigger the back propagation of the result to the root node
            expanded_node->calculateResult();
        }

        ++run_count;
    } while (run_count < _max_runs);
    
    // perform the action - find child node with highest ranking
    OnitamaNode* highest_ranking_child = m_root_node->findHighestRankingChild();
    GameAction best_action = highest_ranking_child->getGameState().getGameAction();

    // only a single option - make a move
    selectedOption = options[0].get();

    // update the blackboard with the selected action
    actorBlackboard->EditValue<int>("Row", best_action.getRow());
    actorBlackboard->EditValue<int>("Col", best_action.getCol());
    actorBlackboard->EditValue<int>("SelectedMove", int(best_action.getMove()));

    // track data for output
    std::set<MOVE> _available_moves = _main_state.getLegalMoves(highest_ranking_child->getActivePlayer());
    std::vector <int> _node_visits;
    std::vector <int> _node_wins;
    std::vector <int> _node_action_row;
    std::vector <int> _node_action_col;

    m_global_blackboard->editValue<AIMath_Global::Vector2f>("AIMove", AIMath_Global::Vector2f(best_action.getRow(), best_action.getCol()));
    m_global_blackboard->editValue<int>("AISelectedMove", int(best_action.getMove()));

    for (int i = 0; i < m_root_node->getBranches().size(); i++)
	{
		int _r = m_root_node->getBranches()[i]->getGameState().getGameAction().getRow();
		int _c = m_root_node->getBranches()[i]->getGameState().getGameAction().getCol();

		_node_wins.push_back(m_root_node->getBranches()[i]->getWins());
		_node_visits.push_back(m_root_node->getBranches()[i]->getVisits());

		_node_action_col.push_back(_c);
		_node_action_row.push_back(_r);

	}

    m_global_blackboard->editValue<std::vector<int>>("AINodeWins", _node_wins);
    m_global_blackboard->editValue<std::vector<int>>("AINodeVisits", _node_visits);
    m_global_blackboard->editValue<std::vector<int>>("AINodeRow", _node_action_row);
    m_global_blackboard->editValue<std::vector<int>>("AINodeCol", _node_action_col);

    delete m_root_node;
}