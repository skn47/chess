#include "Knight.h"
#include "Board.h"

bool Knight::canMove(const Move& move, const Board& board) const {
    if (!move.hasMoved()) return false;

    const Piece* toPiece = board.getPiece(move.to);
    auto [dx, dy] = move.getDeltas();

    if (toPiece && toPiece->getColor() == color) return false;

    bool isLShaped = ((abs(dx) == 2) && (abs(dy) == 1)) || ((abs(dx) == 1) && (abs(dy) == 2));

    return isLShaped;
}
