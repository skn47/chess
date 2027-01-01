#pragma once

#include "Piece.h"

class Pawn : public Piece {
public:
    using Piece::Piece;

    bool checkMoveGeometry(const Move& move) const override;
};
