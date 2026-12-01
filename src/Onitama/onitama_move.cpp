#include "onitama_move.h"


OnitamaMove::OnitamaMove() : m_start_coordinate{}, m_end_coordinate{}, m_move_card{INVALID} {

}

OnitamaMove::OnitamaMove(std::pair<int, int> start, std::pair<int, int> end, int move_card) {
    m_start_coordinate = start;
    m_end_coordinate = end;
    m_move_card = MOVE_CARD(move_card);
}

OnitamaMove::OnitamaMove(const OnitamaMove& rhs) {
    m_start_coordinate = rhs.m_start_coordinate;
    m_end_coordinate = rhs.m_end_coordinate;
    m_move_card = rhs.m_move_card;
}

std::pair<int, int> OnitamaMove::getStartingCoordinate() const {
    return m_start_coordinate;
}

std::pair<int, int> OnitamaMove::getEndingCoordinate() const {
    return m_end_coordinate;
}

MOVE_CARD OnitamaMove::getMoveCard() const {
    return m_move_card;
}

bool OnitamaMove::operator==(const OnitamaMove& rhs) const {
    return m_start_coordinate == rhs.m_start_coordinate &&
           m_end_coordinate == rhs.m_end_coordinate &&
           m_move_card == rhs.m_move_card;
}

bool OnitamaMove::operator<(const OnitamaMove& rhs) const {
    return m_start_coordinate < rhs.m_start_coordinate &&
           m_end_coordinate < rhs.m_end_coordinate &&
           m_move_card < rhs.m_move_card;
}