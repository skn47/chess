#include "King.h"

bool King::checkMoveGeometry(const Move& move) const  {
    auto [dx, dy] = move.getDeltas();

    bool movedByOne = (abs(dx) <= 1) && (abs(dy) <= 1);

    return movedByOne;
}
