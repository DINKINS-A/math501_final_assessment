#pragma once
#include "../AI_Framework/framework.h"
#include "onitama_node.h"
#include "ai_blackboard_global_onitama.h"

class MCTS_Reasoner : public AIReasonerBase {
private:
    OnitamaNode* m_root_node;
    AIBlackboard_GlobalOnitama* m_global_blackboard;

public:
    bool Init(std::string _id, AIBrainBlackboardBase& _context) override;
    void Think() override;
};