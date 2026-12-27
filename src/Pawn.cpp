#include "Pawn.h"
#include "Board.h"

bool Pawn::canMove(const Move& move, const Board& board) const {
    if (move.from == move.to) return false;

    const Piece* toPiece = board.getPiece(move.to);

    if (toPiece && toPiece->getColor() == color) return false;

    auto [dx, dy] = move.getDeltas();


};
