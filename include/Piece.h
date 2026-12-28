#pragma once

#include "Types.h"

class Board;

class Piece {
protected:
    Pos pos;
    bool color;

public:
    Piece(Pos startPos, bool color);

    virtual ~Piece() = default;

    virtual bool canMove(const Move& move, const Board& board) const = 0;

    void setPos(Pos newPos) { pos = newPos; }
    Pos getPos() const { return pos; }
    bool getColor() const { return color; }
};
