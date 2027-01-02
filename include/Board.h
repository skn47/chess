#pragma once

#include <memory>

#include "Piece.h"
#include "Types.h"

class Board {
private:
    // !!!!!!!!!!!!!!!!!!!!! fix this later not thread safe
    mutable std::unique_ptr<Piece> grid[8][8];
    mutable Pos kingPos[2];

    std::size_t halfMoveClock = 0;

    bool pathIsClear(Pos from, Pos to) const;
    bool isPseudoLegalMove(Move move, bool turn) const;
    bool isInCheck(bool turn) const;
    bool isLegalMove(Move move, bool turn) const;

    bool hasLegalMoves(bool turn) const;

    bool isInsufficientMaterial() const;
    bool isThreefoldRepitition() const;

    std::unique_ptr<Piece>& operator()(Pos pos) { return grid[7 - pos.y][pos.x]; }
    std::unique_ptr<Piece>& operator()(Pos pos) const { return grid[7 - pos.y][pos.x]; }

public:
    Board(); // set starting pieces

    const Piece* getPiece(Pos pos) const { return pos.inBounds() ? grid[7 - pos.y][pos.x].get() : nullptr; }

    bool attemptMove(Move move, bool turn);

    GameState getGamestate(bool turn) const;
};
