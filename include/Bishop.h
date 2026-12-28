#pragma once

#include "Piece.h"

class Bishop : public Piece {
public:
    using Piece::Piece;

    bool canMove(const Move& move, const Board& board) const override;
};
