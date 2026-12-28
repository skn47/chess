#pragma once

#include "Piece.h"

class Knight : public Piece {
public:
    using Piece::Piece;

    bool canMove(const Move& move, const Board& board) const override;
};
