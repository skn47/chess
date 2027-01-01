#pragma once

#include "Piece.h"

class Knight : public Piece {
public:
    using Piece::Piece;

    bool checkMoveGeometry(const Move& move) const override;
};
