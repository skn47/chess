#pragma once

#include "Piece.h"

class Queen : public Piece {
public:
    using Piece::Piece;

    bool checkMoveGeometry(const Move& move) const override;
};
