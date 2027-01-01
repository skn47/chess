#pragma once

#include "Piece.h"

class Bishop : public Piece {
public:
    using Piece::Piece;

    bool checkMoveGeometry(const Move& move) const override;
};
