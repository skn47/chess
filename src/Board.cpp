#include "Board.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"
#include "Pawn.h"

Board::Board() {
    // white
    (*this)({0, 0}) = std::make_unique<Rook>(Pos{0, 0}, 1);
    (*this)({1, 0}) = std::make_unique<Knight>(Pos{1, 0}, 1);
    (*this)({2, 0}) = std::make_unique<Bishop>(Pos{2, 0}, 1);
    (*this)({3, 0}) = std::make_unique<Queen>(Pos{3, 0}, 1);
    (*this)({4, 0}) = std::make_unique<King>(Pos{4, 0}, 1);
    (*this)({5, 0}) = std::make_unique<Bishop>(Pos{5, 0}, 1);
    (*this)({6, 0}) = std::make_unique<Knight>(Pos{6, 0}, 1);
    (*this)({7, 0}) = std::make_unique<Rook>(Pos{7, 0}, 1);
    for (std::size_t x = 0; x < 8; ++x) {
        (*this)({x, 1}) = std::make_unique<Pawn>(Pos{x, 1}, 1);
    }

    // black
    (*this)({0, 7}) = std::make_unique<Rook>(Pos{0, 7}, 0);
    (*this)({1, 7}) = std::make_unique<Knight>(Pos{1, 7}, 0);
    (*this)({2, 7}) = std::make_unique<Bishop>(Pos{2, 7}, 0);
    (*this)({3, 7}) = std::make_unique<Queen>(Pos{3, 7}, 0);
    (*this)({4, 7}) = std::make_unique<King>(Pos{4, 7}, 0);
    (*this)({5, 7}) = std::make_unique<Bishop>(Pos{5, 7}, 0);
    (*this)({6, 7}) = std::make_unique<Knight>(Pos{6, 7}, 0);
    (*this)({7, 7}) = std::make_unique<Rook>(Pos{7, 7}, 0);
    for (std::size_t x = 0; x < 8; ++x) {
        (*this)({x, 6}) = std::make_unique<Pawn>(Pos{x, 6}, 0);
    }
}

bool Board::pathIsClear(Pos from, Pos to) const {
    if (from == to) return true;

    int dx = (to.x > from.x) - (to.x < from.x);
    int dy = (to.y > from.y) - (to.y < from.y);

    Pos pos{from.x + static_cast<std::size_t>(dx), from.y + static_cast<std::size_t>(dy)};

    while (pos.inBounds() && pos != to) {
        if (getPiece(pos)) {
            return false;
        }

        pos.x += static_cast<std::size_t>(dx);
        pos.y += static_cast<std::size_t>(dy);
    }

    return true;
}

bool Board::tryMove(Move move, bool turn) {
    Pos fromPos = move.from, toPos = move.to;

    if (!fromPos.inBounds() || !toPos.inBounds()) return false;

    std::unique_ptr<Piece>& fromPiece = (*this)(fromPos);
    std::unique_ptr<Piece>& toPiece = (*this)(toPos);

    if (!fromPiece || fromPiece->getColor() != turn) return false;

    if (fromPiece->canMove(move, *this)) {
        toPiece = std::move(fromPiece);

        return true;
    }
    else {
        return false;
    }
}
