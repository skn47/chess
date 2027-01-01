#include "Bishop.h"

bool Bishop::checkMoveGeometry(const Move& move) const {
    auto [dx, dy] = move.getDeltas();

    return abs(dx) == abs(dy);
}
