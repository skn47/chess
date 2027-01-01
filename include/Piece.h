#pragma once

#include "Types.h"

class Board;

class Piece {
protected:
    PieceType type;
    bool color;

public:
    Piece(PieceType pieceType, bool startColor) : type(pieceType), color(startColor) {}

    virtual ~Piece() = default;

    virtual bool checkMoveGeometry(const Move& move) const = 0;

    bool getColor() const { return color; }
    PieceType getType() const { return type; }
};
