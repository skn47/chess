#pragma once

#include <memory>

#include "Piece.h"
#include "Types.h"

class Board {
private:
  std::unique_ptr<Piece> grid[8][8];
  Pos kingPos[2];

  bool pathIsClear(Pos from, Pos to) const;
  bool isPseudoLegalMove(Move move, bool turn) const;
  bool isInCheck(bool turn) const;
  bool isLegalMove(Move move, bool turn);

  std::unique_ptr<Piece>& operator()(Pos pos) { return grid[7 - pos.y][pos.x]; }
  const std::unique_ptr<Piece>& operator()(Pos pos) const { return grid[7 - pos.y][pos.x]; }

public:
    Board(); // set starting pieces

    const Piece* getPiece(Pos pos) const { return pos.inBounds() ? grid[7 - pos.y][pos.x].get() : nullptr; } // read-only reference to piece for display

    bool tryMove(Move move, bool turn);

    GameState getGamestate(bool turn) const;
};
