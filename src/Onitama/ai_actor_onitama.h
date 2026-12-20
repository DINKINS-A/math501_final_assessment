#pragma once
#include "../AI_Framework/framework.h"

class GameController;

class AIActor_Onitama : public AIActorBase {
public:
    AIActor_Onitama();
    ~AIActor_Onitama();

    // AIActorBase overrides
    bool Init(std::string _id, AIConstructorBase& _constructor) override;
    void SetGameContext(GameController& _gameController);
    void Update(float _dt) override;
    void PreTransition() override;//State Transition Functions

    void MakeMove(std::pair<int, int> _start, std::pair<int, int> _end, int move);
    void Pass();

    GameController* gameController;
};