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

void AIBlackboard_GlobalOnitama::reset() {
    if (m_instance) {
        delete m_instance;
        m_instance = nullptr;
    }
}

std::map<std::string, bool>& AIBlackboard_GlobalOnitama::getMap(bool*) {
    return m_datamap_bool;
}

std::map<std::string, float>& AIBlackboard_GlobalOnitama::getMap(float*) { 
    return m_datamap_float; 
}

std::map<std::string, std::vector<int>>& AIBlackboard_GlobalOnitama::getMap(std::vector<int>*) { 
    return m_datamap_int_vec; 
}

std::map<std::string, std::string>& AIBlackboard_GlobalOnitama::getMap(std::string*) { 
    return m_datamap_str; 
}

std::map<std::string, AIMath_Global::Vector2f>& AIBlackboard_GlobalOnitama::getMap(AIMath_Global::Vector2f*) { 
    return m_datamap_vec2f; 
}

std::map<std::string, int>& AIBlackboard_GlobalOnitama::getMap(int*) {
    return m_datamap_int;
}

std::map<std::string, GameState>& AIBlackboard_GlobalOnitama::getMap(GameState*) {
    return m_datamap_game_state;
}

std::map<std::string, std::pair<int, int>>& AIBlackboard_GlobalOnitama::getMap(std::pair<int, int>*) {
    return m_datamap_pair_int;
}

std::map<std::string, std::vector<std::pair<int, int>>>& AIBlackboard_GlobalOnitama::getMap(std::vector<std::pair<int, int>>*) {
    return m_datamap_vec_pair_int;
}

std::map<std::string, std::vector<OnitamaMove>>& AIBlackboard_GlobalOnitama::getMap(std::vector<OnitamaMove>*) {
    return m_datamap_vec_onitama_move;
}
