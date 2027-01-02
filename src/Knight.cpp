#include "Knight.h"

bool Knight::checkMoveGeometry(const Move& move) const {
    auto [dx, dy] = move.getDeltas();

    bool isLShaped = ((abs(dx) == 2) && (abs(dy) == 1)) || ((abs(dx) == 1) && (abs(dy) == 2));

    return isLShaped;
}

std::vector<Pos> Knight::getCandidateDestinations(Pos from) const {
    std::vector<Pos> destinations;
    destinations.reserve(8);

    constexpr int dirs[8][2] = {
        {1, 2}, {2, 1}, {-1, 2}, {-2, 1}, {-1, -2}, {-2, -1}, {1, -2}, {2, -1}
    };

    for (auto [dx, dy] : dirs) {
        Pos cur{from.x + dx, from.y + dy};

        if (cur.inBounds()) {
            destinations.emplace_back(cur);
        }
    }

    return destinations;
}
