#include "ai_brain_onitama.h"
#include "mcts_reasoner.h"

bool AIBrain_Onitama::Init(AIConstructorBase& _constructor, AIActorBase& _actorContext) {
    brainBlackboard = std::make_unique<AIBrainBlackboard>();
    brainBlackboard->Init(_actorContext);

    brainReasoner = std::make_unique<MCTS_Reasoner>();
    brainReasoner->SetOptions(_constructor);
    brainReasoner->Init("MCTS Reasoner", *brainBlackboard);

    return true;
}

void AIBrain_Onitama::Update() {
    // call the reasoner to get the selected action
    brainReasoner->Update();
}