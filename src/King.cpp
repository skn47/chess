#include "King.h"
#include "Board.h"

bool King::canMove(const Move& move, const Board& board) const  {
    if (!move.hasMoved()) return false;

    const Piece* toPiece = board.getPiece(move.to);
    auto [dx, dy] = move.getDeltas();

    if (toPiece && toPiece->getColor() == color) return false;

    bool movedByOne = (abs(dx) <= 1) && (abs(dy) <= 1);

    return movedByOne;
}
