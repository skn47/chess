#include "Rook.h"

bool Rook::checkMoveGeometry(const Move& move) const {
    auto [dx, dy] = move.getDeltas();

    if (dx && dy) return false;

    return true;
}

std::vector<Pos> Rook::getCandidateDestinations(Pos from) const {
    std::vector<Pos> destinations;
    destinations.reserve(14);

    addDestinations(
        from,
        1,
        {{0, 1}, {-1, 0}, {0, -1}, {1, 0}},
        destinations
    );

    return destinations;
}
