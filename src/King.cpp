#include "King.h"

bool King::checkMoveGeometry(const Move& move) const  {
    auto [dx, dy] = move.getDeltas();

    bool movedByOne = (abs(dx) <= 1) && (abs(dy) <= 1);

    return movedByOne;
}

std::vector<Pos> King::getCandidateDestinations(Pos from) const {
    std::vector<Pos> destinations;
    destinations.reserve(8);

    addDestinations(
        from,
        0,
        {{1, 1}, {-1, 1}, {-1, -1}, {1, -1}, {0, 1}, {-1, 0}, {0, -1}, {1, 0}},
        destinations
    );

    return destinations;
}
