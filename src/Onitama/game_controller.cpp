#include "game_controller.h"
#include <godot_cpp/core/class_db.hpp>

GameController::GameController() {
    m_game_running = false;

    // obtain Math and Random singletons
    m_global_random = AIRandom_Global::getInstance();
    m_global_math = AIMath_Global::getInstance();
    m_global_blackboard = AIBlackboard_GlobalOnitama::getInstance();
}

GameController::~GameController() {

}

void GameController::_bind_methods() {
    ClassDB::bind_method(D_METHOD("init"), &GameController::init);
    ClassDB::bind_method(D_METHOD("setupGame"), &GameController::setupGame);
    ClassDB::bind_method(D_METHOD("update"), &GameController::update);
    ClassDB::bind_method(D_METHOD("handleMousePress"), &GameController::handleMousePress);
    ClassDB::bind_method(D_METHOD("makeMove", "start_row", "start_col", "end_row", "end_col", "move"), &GameController::makeMove);
    ClassDB::bind_method(D_METHOD("getBoardState"), &GameController::getBoardState);
    ClassDB::bind_method(D_METHOD("isGameRunning"), &GameController::isGameRunning);
}

//Initialization
void GameController::init() {
    initAI();
    initGame();
}

//Events and Game Loop
/*
 * Update is called each frame and should only contain code designed to be called this often
 * Will be invoked by Godot's function
 */
int GameController::update(float dt) {
    if (m_turn_state == TurnState::SETUP)
    {
        startGame();
    }

    if (m_game_running)
    {
        if (m_turn_state == TurnState::END_TURN) {
            nextTurn();
        }
        else if (m_turn_state == TurnState::AI_TAKING_TURN)
        {
            aiTurn();
        }
    }
    return m_turn_state;
}

void GameController::handleKeyPress() {
    if (!m_game_running)
        return;
} // TODO see how to interface with godot

void GameController::handleMousePress() {
    if (!m_game_running)
        return;
    // TODO don't automatically progress human player's turn
    std::set<OnitamaMove> legal_moves = m_main_game_state.getLegalMoves(m_marker_turn);
    size_t random_move = rand() % legal_moves.size();
    auto it = legal_moves.begin();
    for (size_t index = 0; index < random_move; ++index)
        it++;

    auto starting_coordinate = it->getStartingCoordinate();
    auto ending_coordinate = it->getEndingCoordinate();
    makeMove(starting_coordinate.first, starting_coordinate.second, ending_coordinate.first, ending_coordinate.second, it->getMoveCard());
            
    progressNextTurn();
} // TODO see how to interface with godot

/*
 * makeMove will update the game board with the provided row,col.
 * The move should be a valid one, checked by isValidMove().
 */
void GameController::makeMove(int start_row, int start_col, int end_row, int end_col, int move) {
    std::pair<int, int> start = std::pair<int, int>(start_row, start_col);
    std::pair<int, int> end(end_row, end_col);
    OnitamaMove newMove(start, end, move);
    m_main_game_state.setAndApplyAction(GameAction(newMove, m_marker_turn));
}

// Game Status
void GameController::startGame() {
    m_game_running = true;

    if (m_marker_turn == ai_marker)
        m_turn_state = TurnState::AI_TAKING_TURN;
    else if (m_marker_turn == player_marker)
        m_turn_state = TurnState::WAITING;
}

/*
* SetupGame will initialise the game, setting the starting player, and updating the global blackboard with this information
* The game state will then be set to game running
*/
void GameController::setupGame() {
    m_global_blackboard->addNewValue<int>("PlayerMarker", player_marker);
    m_global_blackboard->addNewValue<int>("AIMarker", ai_marker);
    m_global_blackboard->addNewValue<int>("MaxRuns", MAX_RUNS);
    updateBlackboardState();

    StartingPlayer _starter = startingPlayer;

    if (_starter == StartingPlayer::RANDOM)
    {
        float _turn = m_global_random->GetRandom01();
   
        if (_turn >= 0.5f)
        {
            _starter = StartingPlayer::AI;
        }
        else
        {
            _starter = StartingPlayer::HUMAN;
        }
    }

    if (_starter == StartingPlayer::AI)
    {
        m_marker_turn = ai_marker;
   
    }
    else  if (_starter == StartingPlayer::HUMAN)
    {
        m_marker_turn = player_marker;
 
    }

    m_turn_state = SETUP;
}

bool GameController::isGameRunning() {
    return m_game_running;
}

// Game Status
void GameController::nextTurn() {
    updateBlackboardState();

    bool winner = checkWin();

    if (!winner) {
        m_marker_turn = getOppositeMarker(m_marker_turn);

        if (m_marker_turn == ai_marker)
            m_turn_state = TurnState::AI_TAKING_TURN;
        else
            m_turn_state = TurnState::WAITING;
    }
}

void GameController::aiTurn() {
    m_ai_opponent.Update(1.f);
    progressNextTurn();
}

bool GameController::isValidMove(size_t row, size_t col) {
    return m_main_game_state.getGameBoard().isLegalMoveForPlayer(row, col, m_marker_turn);
}

void GameController::updateBlackboardState() {
    m_global_blackboard->editValue<GameState>("GameState", m_main_game_state);
}

void GameController::stopGame() {
    m_game_running = false;
}

void GameController::progressNextTurn() {
    m_turn_state = TurnState::END_TURN;
}

// Initialization
void GameController::initGame() {
    m_turn_state = TurnState::WAITING;
}

// Gets and Checks
BOARD_SQUARE_STATE GameController::getOppositeMarker(BOARD_SQUARE_STATE marker) {
    if (marker != P1_KING && marker != P2_KING) return NONE;
    return marker == P1_KING ? P2_KING : P1_KING;
}

bool GameController::checkWin() {
    BOARD_SQUARE_STATE winner = m_main_game_state.checkWin();
     if (winner != NONE)
        stopGame();
    return winner != NONE;
}

Array GameController::getBoardState() const {
    Array board_state {};
    for (BOARD_SQUARE_STATE& square_state: m_main_game_state.getGameBoard().getBoardState())
        board_state.append(square_state);
    return board_state;
}

// AI Initialization
void GameController::initAI() {
    m_mcts_constructor.Init();
    m_mcts_constructor.DefineAI();

    m_ai_opponent.Init("AI", m_mcts_constructor);
    m_ai_opponent.SetGameContext(*this);
}