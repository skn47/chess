#include "Board.h"

bool Board::pathIsClear(Pos from, Pos to) const {
    if (from == to) return true;

    int dx = (to.x > from.x) - (to.x < from.x);
    int dy = (to.y > from.y) - (to.y < from.y);

    Pos pos{from.x + static_cast<std::size_t>(dx), from.y + static_cast<std::size_t>(dy)};

    while (pos != to && pos.inBounds()) {
        if (getPiece(pos)) {
            return false;
        }

        pos.x += static_cast<std::size_t>(dx);
        pos.y += static_cast<std::size_t>(dy);
    }

    return true;
}
