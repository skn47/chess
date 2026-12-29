#pragma once

#include <cstdlib>
#include <utility>

enum class PieceType : std::size_t {
    PAWN,
    ROOK,
    KNIGHT,
    BISHOP,
    QUEEN,
    KING,
};

struct Pos {
    std::size_t x, y;

    bool operator==(const Pos& other) const { return x == other.x && y == other.y; }

    bool inBounds(std::size_t m = 8, std::size_t n = 8) const { return x < m && y < n; }
};

struct Move {
    Pos from, to;

    bool hasMoved() const { return from != to; }
    std::pair<int,int> getDeltas() const { return {to.x - from.x, to.y - from.y}; }
};
