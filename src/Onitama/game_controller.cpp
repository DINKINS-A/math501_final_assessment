#include "game_controller.h"

GameController::GameController() {
    m_game_running = false;

    // obtain Math and Random singletons
    m_global_random = AIRandom_Global::getInstance();
    m_global_math = AIMath_Global::getInstance();
    m_global_blackboard = AIBlackboard_GlobalOnitama::getInstance();
}

GameController::~GameController() {

}

//Initialization
void GameController::Init() {
    initAI();
    initGame();
}

//Events and Game Loop
/*
 * Update is called each frame and should only contain code designed to be called this often
 * Will be invoked by Godot's function
 */
void GameController::update(float dt) {
    if (m_turn_tate= TurnState::SETUP)
    {
        startGame();
    }

    if (m_game_running)
    {
        if (m_turn_tate= TurnState::END_TURN) {
            nextTurn();
        }
        else if (m_turn_tate= TurnState::AI_TAKING_TURN)
        {
            aiTurn();
        }
    }
}

void GameController::handleKeyPress() {
    if (!m_game_running)
        return;
} // TODO see how to interface with godot

void GameController::handleMousePress() {
    if (!m_game_running)
        return;
} // TODO see how to interface with godot

/*
 * makeMove will update the game board with the provided row,col.
 * The move should be a valid one, checked by isValidMove().
 */
void GameController::makeMove(size_t row, size_t col, int move) {
    m_main_game_state.setAndApplyAction(GameAction(row, col, m_marker_turn, move));
}

// Game Status
void GameController::startGame() {
    m_game_running = true;

    if (m_marker_turn == ai_marker)
        m_turn_tate = TurnState::AI_TAKING_TURN;
    else if (m_marker_turn == player_marker)
        m_turn_tate = TurnState::WAITING;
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
        m_marker_turn= player_marker;
 
    }
}

bool GameController::isGameRunning() {
    return m_game_running;
}

void GameController::_bind_methods() {
    //TODO EXPOSE NECESSARY FUNCTIONS
}

// Game Status
void GameController::nextTurn() {
    updateBlackboardState();

    bool winner = checkWin();

    if (!winner) {
        m_marker_turn = getOppositeMarker(m_marker_turn);

        if (m_marker_turn == ai_marker)
            m_turn_tate = TurnState::AI_TAKING_TURN;
        else
            m_turn_tate = TurnState::WAITING;
    }
}

void GameController::aiTurn() {
    m_ai_opponent.Update(1.f);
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
    m_turn_tate = TurnState::END_TURN;
}

// Initialization
void GameController::initGame() {
    m_turn_tate = TurnState::WAITING;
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

// AI Initialization
void GameController::initAI() {
    m_mcts_constructor.Init();
    m_mcts_constructor.DefineAI();

    m_ai_opponent.Init("AI", m_mcts_constructor);
    m_ai_opponent.SetGameContext(*this);
}