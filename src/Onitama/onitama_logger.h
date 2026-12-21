#pragma once

#include <fstream>
#include <godot_cpp/classes/object.hpp>

#include "ai_blackboard_global_onitama.h"

using namespace godot;

class OnitamaLogger: public Object {
GDCLASS(OnitamaLogger, Object);

private:
    std::string m_file_name_prefix = "onitama_mcts_experiment_result_";
    std::string m_table_header = "TRIAL #, WON, MOVES TAKEN, BLUNDERS, OPPORTUNITIES SEIZED, AI PIECE COUNT, OPP PIECE COUNT\n";

    AIBlackboard_GlobalOnitama* m_global_blackboard;
    AILogger_Global* m_global_logger;

protected:
    static void _bind_methods();

public:
    OnitamaLogger();
    void logResultsHeader(int experiment_number);
    void logResultsData(int experiment_number, int trial_number, bool trial_result);
};