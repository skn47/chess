#include "Bishop.h"

bool Bishop::checkMoveGeometry(const Move& move) const {
    auto [dx, dy] = move.getDeltas();

    return abs(dx) == abs(dy);
}

std::vector<Pos> Bishop::getCandidateDestinations(Pos from) const {
    std::vector<Pos> destinations;
    destinations.reserve(13);

    addDestinations(
        from,
        1,
        {{1, 1}, {-1, 1}, {-1, -1}, {1, -1}},
        destinations
    );

    return destinations;
}
