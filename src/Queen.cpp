#include "Queen.h"

bool Queen::checkMoveGeometry(const Move& move) const {
    auto [dx, dy] = move.getDeltas();

    if (dx && dy && (abs(dx) != abs(dy))) return false;

    return true;
}

std::vector<Pos> Queen::getCandidateDestinations(Pos from) const {
    std::vector<Pos> destinations;
    destinations.reserve(27);

    addDestinations(
        from,
        1,
        {{1, 1}, {-1, 1}, {-1, -1}, {1, -1}, {0, 1}, {-1, 0}, {0, -1}, {1, 0}},
        destinations
    );

    return destinations;
}
