#include "Pawn.h"
#include "Board.h"

bool Pawn::canMove(const Move& move, const Board& board) const {
    if (!move.hasMoved()) return false;

    Pos fromPos = move.from, toPos = move.to;
    const Piece* toPiece = board.getPiece(move.to);
    auto [dx, dy] = move.getDeltas();

    if ((color && dy <= 0) || (!color && dy >= 0)) return false;

    // single step
    if (dx == 0 && abs(dy) == 1) {
        return !toPiece;
    }
    // double step only from start rank
    else if (dx == 0 && abs(dy) == 2) {
        bool onStartRank = (color && fromPos.y == 1) || (!color && fromPos.y == 6);
        return onStartRank && !toPiece && board.pathIsClear(fromPos, toPos);
    }
    // diagonal capture
    else if (abs(dx) == 1 && abs(dy) == 1) {
        return toPiece && toPiece->getColor() != color;
    }

    return false;
}
