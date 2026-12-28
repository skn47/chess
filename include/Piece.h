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

    virtual bool canMove(const Move& move, const Board& board) const = 0;

    bool getColor() const { return color; }
    PieceType getType() const { return type; }
};
