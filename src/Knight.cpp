#include "Knight.h"

bool Knight::checkMoveGeometry(const Move& move) const {
    auto [dx, dy] = move.getDeltas();

    bool isLShaped = ((abs(dx) == 2) && (abs(dy) == 1)) || ((abs(dx) == 1) && (abs(dy) == 2));

    return isLShaped;
}

std::vector<Pos> Knight::getCandidateDestinations(Pos from) const {
    std::vector<Pos> destinations;
    destinations.reserve(8);

    addDestinations(
        from,
        0,
        {{1, 2}, {2, 1}, {-1, 2}, {-2, 1}, {-1, -2}, {-2, -1}, {1, -2}, {2, -1}},
        destinations
    );

    return destinations;
}
