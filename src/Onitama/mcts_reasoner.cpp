#include "mcts_reasoner.h"
#include <iostream>
#include <algorithm>

bool MCTS_Reasoner::Init(std::string _id, AIBrainBlackboardBase& _context) {
    actorBlackboard = &_context;
    reasonerID = _id;
    m_global_blackboard = AIBlackboard_GlobalOnitama::getInstance();
    return true;
}

void MCTS_Reasoner::Think() {
    // create a new MCTS OnitamaNode which will be used to create the tree
    m_root_node = new OnitamaNode();
    m_root_node->setExplorationConstant(m_global_blackboard->getValue<float>("ExplorationConstant"));
    m_root_node->setSufficiencyThreshold(m_global_blackboard->getValue<float>("SufficiencyThreshold"));
    m_root_node->enableHeuristic(m_global_blackboard->getValue<bool>("HeuristicEnabled"));
    m_root_node->enableSufficiencyThreshold(m_global_blackboard->getValue<bool>("SufficiencyThresholdEnabled"));
    //update blackboard for status tracking
    GameState _main_state = m_global_blackboard->getValue<GameState>("GameState");
    BoardSquareState _player_marker = (BoardSquareState)m_global_blackboard->getValue<int>("PlayerMarker");
    BoardSquareState _ai_marker = (BoardSquareState)m_global_blackboard->getValue<int>("AIMarker");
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
    actorBlackboard->EditValue<std::pair<int, int>>("StartCoord", best_action.getMove().getStartingCoordinate());
    actorBlackboard->EditValue<std::pair<int, int>>("EndCoord", best_action.getMove().getEndingCoordinate());
    actorBlackboard->EditValue<int>("SelectedMove", int(best_action.getMove().getMoveCard()));

    // track data for output
    std::vector<OnitamaMove> _available_moves = _main_state.getLegalMoves(highest_ranking_child->getActivePlayer());
    std::vector <int> _node_visits;
    std::vector <int> _node_wins;
    std::vector <std::pair<int, int>> _node_action_start_coordinate;
    std::vector <std::pair<int, int>> _node_action_end_coordinate;
    std::vector <OnitamaMove> _moves;
    int _blunders = m_global_blackboard->getValue<int>("AIBlunders");
    // blunders if it misses a win
    if (m_global_blackboard->getValue<bool>("CanWinNextTurn") && (highest_ranking_child->getSimulationWinner() != _ai_marker || !highest_ranking_child->isEndState()))
        _blunders++;
    
    int _opponent_piece_count = highest_ranking_child->getGameState().getGameBoard().getPieceCount(_player_marker);
    int _ai_piece_count = highest_ranking_child->getGameState().getGameBoard().getPieceCount(_ai_marker);
    int _opportunities_seized = m_global_blackboard->getValue<int>("OpportunitiesSeized");

    if (_opponent_piece_count != m_global_blackboard->getValue<int>("OpponentPieceCount")) {
        if (_opponent_piece_count < _ai_piece_count) {
            _opportunities_seized++;
        }
    }
    

    //TODO - Update this for starting and ending coordinate
    m_global_blackboard->editValue<AIMath_Global::Vector2f>("AIMove", AIMath_Global::Vector2f(best_action.getMove().getEndingCoordinate().first, best_action.getMove().getEndingCoordinate().second));

    for (int i = 0; i < m_root_node->getBranches().size(); i++)
	{
		std::pair<int, int> _start = m_root_node->getBranches()[i]->getGameState().getGameAction().getMove().getStartingCoordinate();
		std::pair<int, int> _end = m_root_node->getBranches()[i]->getGameState().getGameAction().getMove().getEndingCoordinate();

		_node_wins.push_back(m_root_node->getBranches()[i]->getWins());
		_node_visits.push_back(m_root_node->getBranches()[i]->getVisits());

		_node_action_end_coordinate.push_back(_end);
		_node_action_start_coordinate.push_back(_start);

        if (m_root_node->getBranches()[i]->getGameState().getGameAction().getPlayerMarker() == _ai_marker)
            _moves.push_back(m_root_node->getBranches()[i]->getGameState().getGameAction().getMove());

	}

    std::reverse(_moves.begin(), _moves.end());

    m_global_blackboard->editValue<std::vector<int>>("AINodeWins", _node_wins);
    m_global_blackboard->editValue<std::vector<int>>("AINodeVisits", _node_visits);
    m_global_blackboard->editValue<std::vector<std::pair<int, int>>>("AINodeStartCoordinate", _node_action_start_coordinate);
    m_global_blackboard->editValue<std::vector<std::pair<int, int>>>("AINodeEndCoordinate", _node_action_end_coordinate);
    m_global_blackboard->editValue<std::vector<OnitamaMove>>("AIMoves", _moves);
    m_global_blackboard->editValue<int>("NumAIMoves", m_global_blackboard->getValue<int>("NumAIMoves") + 1);
    m_global_blackboard->editValue<int>("AIBlunders", _blunders);
    m_global_blackboard->editValue<int>("OpponentPieceCount", _opponent_piece_count);
    m_global_blackboard->editValue<int>("AIPieceCount", _ai_piece_count);
    m_global_blackboard->editValue<int>("OpportunitiesSeized", _opportunities_seized);

    delete m_root_node;
}