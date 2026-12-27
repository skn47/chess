#pragma once

#include "Piece.h"

class Rook : public Piece {
public:
  bool canMove(const Move& move, const Board& board) const override;
};
