#include "ai_blackboard_global_onitama.h"

AIBlackboard_GlobalOnitama* AIBlackboard_GlobalOnitama::m_instance = nullptr;

AIBlackboard_GlobalOnitama::AIBlackboard_GlobalOnitama() {

}

AIBlackboard_GlobalOnitama* AIBlackboard_GlobalOnitama::getInstance() {
    if (!m_instance) {
        m_instance = new AIBlackboard_GlobalOnitama();
    }

    return m_instance;
}

std::map<std::string, int>& AIBlackboard_GlobalOnitama::getMap(int*) {
    return m_datamap_int;
}

std::map<std::string, GameState>& AIBlackboard_GlobalOnitama::getMap(GameState*) {
    return m_datamap_game_state;
}

