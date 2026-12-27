#include "Bishop.h"
#include "Board.h"

bool Bishop::canMove(const Move& move, const Board& board) const {
    if (!move.hasMoved()) return false;

    Pos fromPos = move.from, toPos = move.to;
    const Piece* toPiece = board.getPiece(move.to);
    auto [dx, dy] = move.getDeltas();

    if (toPiece && toPiece->getColor() == color) return false;

    if (abs(dx) != abs(dy)) return false;

    return board.pathIsClear(fromPos, toPos);
}
