#pragma once

#include <godot_cpp/classes/object.hpp>

#include "../AI_Framework/framework.h"
#include "game_board.h"
#include "game_state.h"
#include "ai_actor_onitama.h"
#include "ai_constructor_mcts.h"
#include "ai_blackboard_global_onitama.h"

using namespace godot;

class GameController : public Object {
    GDCLASS(GameController, Object);

public:
    enum TurnState { WAITING, AI_TAKING_TURN,  END_TURN, SETUP };
    enum StartingPlayer {RANDOM, AI, HUMAN};

    GameController();
    ~GameController();

    //Initialization
    void init();

    //Events and Game Loop
    int update(float dt);
    void handleKeyPress(); // TODO see how to interface with godot
    void handleMousePress();
    void makeMove(int start_row, int start_col, int end_row, int end_col, int move);

    // Game Status
    void startGame();
    void setupGame();
    
    bool isGameRunning();

protected:
    static void _bind_methods();

private:
    // constants
    const int MAX_RUNS = 1000;

    // status
    bool m_game_running;

    // timing
    // TODO handle within godot

    // Create the initial board and root node for the tree
    GameState m_main_game_state;

    // define the markers used by the AI and the player
    const BOARD_SQUARE_STATE ai_marker = BOARD_SQUARE_STATE::P2_KING;
    const BOARD_SQUARE_STATE player_marker = BOARD_SQUARE_STATE::P1_KING;

    // Status & Tracking
    TurnState m_turn_state;
    BOARD_SQUARE_STATE m_marker_turn = BOARD_SQUARE_STATE::P1_KING;

    // AI
    AIActor_Onitama m_ai_opponent;
    AIConstructor_MCTS m_mcts_constructor;

    // Game Status
    void progressNextTurn();
    void nextTurn();
    void aiTurn();
    bool isValidMove(size_t row, size_t col);
    void updateBlackboardState();
    void stopGame();

    // Initialization
    void initGame();

    // Gets and Checks
    BOARD_SQUARE_STATE getOppositeMarker(BOARD_SQUARE_STATE marker);
    bool checkWin();
    Array getBoardState() const;

    StartingPlayer startingPlayer = StartingPlayer::RANDOM;

    // AI Initialization
    void initAI();

    // Global Access
    AIRandom_Global* m_global_random;
    AIMath_Global* m_global_math;
    AIBlackboard_GlobalOnitama* m_global_blackboard;
};