#pragma once
#include "../AI_Framework/Global/AIBlackboard_Global.h"
#include "game_state.h"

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
    std::map<std::string, int>& getMap(int*);
    std::map<std::string, GameState>& getMap(GameState*);
    // TODO

    std::map<std::string, int> m_datamap_int;
    std::map<std::string, GameState> m_datamap_game_state;

public:
    // singleton class that represents the blackboard 
    AIBlackboard_GlobalOnitama(const AIBlackboard_GlobalOnitama& obj) = delete;

    static AIBlackboard_GlobalOnitama* getInstance();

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