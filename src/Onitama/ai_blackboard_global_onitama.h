#pragma once
#include "../AI_Framework/Global/AIBlackboard_Global.h"
#include "game_state.h"
#include "onitama_move.h"

class AIBlackboard_GlobalOnitama {

private:
    static AIBlackboard_GlobalOnitama* m_instance;
    AIBlackboard_GlobalOnitama();

protected:
    template<typename T>
    auto& getMap() {
        return getMap(static_cast<T*>(nullptr));
    }

    // allowed map types are defined below
    std::map<std::string, bool>& getMap(bool*);
    std::map<std::string, float>& getMap(float*);
    std::map<std::string, std::vector<int>>& getMap(std::vector<int>*);
    std::map<std::string, std::string>& getMap(std::string*); 
    std::map<std::string, AIMath_Global::Vector2f>& getMap(AIMath_Global::Vector2f*); 
    std::map<std::string, int>& getMap(int*);
    std::map<std::string, GameState>& getMap(GameState*);
    std::map<std::string, std::pair<int, int>>& getMap(std::pair<int, int>*);
    std::map<std::string, std::vector<std::pair<int, int>>>& getMap(std::vector<std::pair<int, int>>*);
    std::map<std::string, std::vector<OnitamaMove>>& getMap(std::vector<OnitamaMove>*);

    std::map<std::string, bool> m_datamap_bool;
    std::map<std::string, float> m_datamap_float;
    std::map<std::string, AIMath_Global::Vector2f> m_datamap_vec2f;
    std::map<std::string, std::vector<int> > m_datamap_int_vec;
    std::map<std::string, std::string > m_datamap_str;
    std::map<std::string, int> m_datamap_int;
    std::map<std::string, GameState> m_datamap_game_state;
    std::map<std::string, std::pair<int, int>> m_datamap_pair_int;
    std::map<std::string, std::vector<std::pair<int, int>>> m_datamap_vec_pair_int;
    std::map<std::string, std::vector<OnitamaMove>> m_datamap_vec_onitama_move;

public:
    // singleton class that represents the blackboard 
    AIBlackboard_GlobalOnitama(const AIBlackboard_GlobalOnitama& obj) = delete;

    static AIBlackboard_GlobalOnitama* getInstance();
    static void reset();

    template<typename T>
    void addNewValue(std::string name, T data) {
        getMap<T>()[name] = data;
    }

    template<typename T>
    T getValue(std::string name) {
        return getMap<T>().at(name);
    }

    template<typename T>
    T getAndDeleteValue(std::string name) {
        T _val = getMap<T>().at(name);
        getMap<T>().erase(name);
        return _val;
    }

    template<typename T>
    void editValue(std::string name, T new_value) {
        getMap<T>()[name] = new_value;
    }

    template<typename T>
    void deleteValue(std::string name) {
        getMap<T>().erase(name);
    }

    template<typename T>
    bool hasValue(std::string name) {
        return getMap<T>().contains(name);
    }
};