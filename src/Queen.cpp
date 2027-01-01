#include "Queen.h"

bool Queen::checkMoveGeometry(const Move& move) const {
    auto [dx, dy] = move.getDeltas();

    if (dx && dy && (abs(dx) != abs(dy))) return false;

    return true;
}
