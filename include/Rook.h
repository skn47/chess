#pragma once

#include "Piece.h"

class Rook : public Piece {
public:
    using Piece::Piece;

    bool checkMoveGeometry(const Move& move) const override;
};
