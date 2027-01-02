#include "Pawn.h"

bool Pawn::checkMoveGeometry(const Move& move) const {
    Pos fromPos = move.from;
    auto [dx, dy] = move.getDeltas();

    if ((color && dy <= 0) || (!color && dy >= 0)) return false;

    // single step
    if (dx == 0 && abs(dy) == 1) {
        return true;
    }
    // double step only from start rank
    else if (dx == 0 && abs(dy) == 2) {
        bool onStartRank = (color && fromPos.y == 1) || (!color && fromPos.y == 6);
        return onStartRank;
    }
    // diagonal capture
    else if (abs(dx) == 1 && abs(dy) == 1) {
        return true;
    }

    return false;
}

std::vector<Pos> Pawn::getCandidateDestinations(Pos from) const {
    std::vector<Pos> destinations;
    destinations.reserve(4);

    addDestinations(
        from,
        0,
        {{0, 1}, {0, 2}, {-1, 1}, {1, 1}},
        destinations
    );

    return destinations;
}
