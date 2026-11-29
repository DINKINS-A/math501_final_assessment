#pragma once
#include <utility>

// used to track all possible moves
enum MOVE_CARD { INVALID = -1, TIGER, CRAB, MONKEY, CRANE, DRAGON, ELEPHANT, MANTIS, BOAR,
             FROG, GOOSE, HORSE, EEL, RABBIT, ROOSTER, OX, COBRA};

class OnitamaMove {

private:
    std::pair<int, int> m_start_coordinate;
    std::pair<int, int> m_end_coordinate;
    MOVE_CARD m_move_card;

public:
    OnitamaMove();
    OnitamaMove(std::pair<int, int> start, std::pair<int, int> end, int move);
    OnitamaMove(const OnitamaMove& rhs);

    std::pair<int, int> getStartingCoordinate() const;
    std::pair<int, int> getEndingCoordinate() const;
    MOVE_CARD getMoveCard() const;

    bool operator==(const OnitamaMove& rhs) const;
    bool operator<(const OnitamaMove& rhs) const;
};