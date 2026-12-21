#pragma once

#include <godot_cpp/classes/object.hpp>
#include <godot_cpp/core/binder_common.hpp>

#include "../AI_Framework/framework.h"
#include "game_board.h"
#include "game_state.h"
#include "ai_actor_onitama.h"
#include "ai_constructor_mcts.h"
#include "ai_blackboard_global_onitama.h"

using namespace godot;

enum TurnState { WAITING, AI_TAKING_TURN,  END_TURN, SETUP };

enum StartingPlayer {RANDOM, AI, HUMAN};

VARIANT_ENUM_CAST(TurnState);
VARIANT_ENUM_CAST(BoardSquareState);

class GameController : public Object {
    GDCLASS(GameController, Object);

public:

    GameController();
    ~GameController();

    //Initialization
    void init(int max_iterations, float exploration_constant, float sufficiency_threshold, bool heuristic_enabled, bool sufficiency_threshold_enabled);

    //Events and Game Loop
    int update(float dt);
    void handleKeyPress(); // TODO see how to interface with godot
    void handleMousePress();
    void makeMove(int start_row, int start_col, int end_row, int end_col, int move);
    void pass();

    // Game Status
    void startGame();
    void setupGame();
    
    bool isGameRunning();

    BoardSquareState getWinner();

protected:
    static void _bind_methods();

private:
    // MCTS Parameters
    int m_max_iterations = 50000;
    float m_exploration_constant = 2.0f;
    float m_sufficiency_threshold = 0.6f;
    bool m_use_heuristic = false;
    bool m_use_sufficiency_threshold = false;

    // status
    bool m_game_running;

    // Create the initial board and root node for the tree
    GameState m_main_game_state;

    // define the markers used by the AI and the player
    const BoardSquareState ai_marker = BoardSquareState::P2_KING;
    const BoardSquareState player_marker = BoardSquareState::P1_KING;

    // Status & Tracking
    TurnState m_turn_state;
    BoardSquareState m_turn_marker = BoardSquareState::P1_KING;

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
    void resetBlackboard();

    // Initialization
    void initGame();

    // Gets and Checks
    BoardSquareState getOppositeMarker(BoardSquareState marker);
    bool checkWin();
    Array getBoardState() const;
    TurnState getTurnState() const;
    BoardSquareState getTurnMarker() const;
    Array getPlayerOneMoves() const;
    Array getPlayerTwoMoves() const;
    int getExtraMoveCard() const;
    Array GetMoveStartCoord() const;
    Array GetMoveEndCoord() const;

    StartingPlayer startingPlayer = StartingPlayer::RANDOM;

    // AI Initialization
    void initAI();

    // Global Access
    AIRandom_Global* m_global_random;
    AIMath_Global* m_global_math;
    AIBlackboard_GlobalOnitama* m_global_blackboard;
};