#pragma once

#include <memory>

#include "Piece.h"

// use board to manage lifecycles of pieces + reading board for potential moves
class Board {
private:
  std::unique_ptr<Piece> grid[8][8];

public:
    Board(); // set starting pieces

    bool pathIsClear(Pos from, Pos to) const; // ray marching on sliding pieces i.e. queen, rook, bishop

    const Piece* getPiece(Pos pos) const { return pos.inBounds() ? grid[pos.x][pos.y].get() : nullptr; } // read-only reference to piece for display

    bool tryMove(Move move, bool turn);
};
