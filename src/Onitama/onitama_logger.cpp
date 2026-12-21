#include "../AI_Framework/Global/AILogger_Global.h"
#include "onitama_logger.h"
#include <godot_cpp/core/class_db.hpp>

OnitamaLogger::OnitamaLogger() {
    m_global_logger = AILogger_Global::getInstance();

    // prepend the time the experiment was logged to the file name
    auto now = std::chrono::system_clock::now();
    const std::time_t current_time = std::chrono::system_clock::to_time_t(now);

    m_file_name_prefix = std::ctime(&current_time);
    // get rid of newline and replace spaces with underscores
    // replace colons with dashes to make platfrom agnostic
    m_file_name_prefix = m_file_name_prefix.substr(0, m_file_name_prefix.size()-1);
    std::replace(m_file_name_prefix.begin(), m_file_name_prefix.end(), ' ', '_');
    std::replace(m_file_name_prefix.begin(), m_file_name_prefix.end(), ':', '-');
    m_file_name_prefix += "_onitama_mcts_experiment_result_";

}

void OnitamaLogger::_bind_methods() {
    ClassDB::bind_method(D_METHOD("logResultsHeader", "experiment_number"), &OnitamaLogger::logResultsHeader);
    ClassDB::bind_method(D_METHOD("logResultsData", "experiment_number", "trial_number", "trial_result"), &OnitamaLogger::logResultsData);
}

void OnitamaLogger::logResultsHeader(int experiment_number) {
    std::string file_name = m_file_name_prefix + std::to_string(experiment_number) + ".csv";
    std::ofstream output_file(file_name);
    if (!output_file.is_open()) {
        m_global_logger->EnableLogging(true);
        m_global_logger->LogError("Could not open file: " + file_name);
        m_global_logger->EnableLogging(false);
        return;
    }

    AIBlackboard_GlobalOnitama* global_blackboard = AIBlackboard_GlobalOnitama::getInstance();

    // Gather settings data
    int max_iterations = global_blackboard->getValue<int>("MaxRuns");
    float exploration_constant = global_blackboard->getValue<float>("ExplorationConstant");
    float sufficiency_threshold = global_blackboard->getValue<float>("SufficiencyThreshold");
    bool heuristic_enabled = global_blackboard->getValue<bool>("HeuristicEnabled");
    bool sufficiency_threshold_enabled = global_blackboard->getValue<bool>("SufficiencyThresholdEnabled");

    // Write settings
    output_file << "EXPERIMENT #: " + std::to_string(experiment_number) + "\n";
    output_file << "EXPLORATION CONSTANT: " + std::to_string(exploration_constant) + "\n";
    output_file << "SUFFICIENCY THRESHOLD: " + std::to_string(sufficiency_threshold) + "\n";
    output_file << "HEURISTIC ENABLED: " + std::to_string(heuristic_enabled) + "\n";
    output_file << "SUFFICIENCY THRESHOLD ENABLED: " + std::to_string(sufficiency_threshold_enabled) + "\n\n";

    // Write table header
    output_file << m_table_header;
    output_file.close();
}

void OnitamaLogger::logResultsData(int experiment_number, int trial_number, bool trial_result) {
    std::string file_name = m_file_name_prefix + std::to_string(experiment_number) + ".csv";
    std::ofstream output_file(file_name, std::ios::app);
    if (!output_file.is_open()) {
        m_global_logger->EnableLogging(true);
        m_global_logger->LogError("Could not open file: " + file_name);
        m_global_logger->EnableLogging(false);
        return;
    }

    AIBlackboard_GlobalOnitama* global_blackboard = AIBlackboard_GlobalOnitama::getInstance();

    // Get data
    int num_moves_taken = global_blackboard->getValue<int>("NumAIMoves");
    int blunders = global_blackboard->getValue<int>("AIBlunders");
    int opp_piece_count = global_blackboard->getValue<int>("OpponentPieceCount");
    int ai_piece_count = global_blackboard->getValue<int>("AIPieceCount");
    int opportunities_seized = global_blackboard->getValue<int>("OpportunitiesSeized");

    // Write data
    output_file << std::to_string(trial_number) + ", " + std::to_string(trial_result) + ", " + std::to_string(num_moves_taken) + ", ";
    output_file << std::to_string(blunders) + ", " + std::to_string(opportunities_seized) + ", " + std::to_string(ai_piece_count) + ", ";
    output_file << std::to_string(opp_piece_count) + "\n";

    output_file.close();
}