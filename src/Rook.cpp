#include "Rook.h"

bool Rook::checkMoveGeometry(const Move& move) const {
    auto [dx, dy] = move.getDeltas();

    if (dx && dy) return false;

    return true;
}
