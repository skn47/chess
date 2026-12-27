#pragma once

#include <cstddef>
#include <utility>

struct Pos {
    std::size_t x, y; // should always be valid implicitly

    bool operator==(const Pos& other) const { return x == other.x && y == other.y; }
};

struct Move {
    Pos from, to;

    std::pair<int,int> getDeltas() const { return {to.x - from.x, to.y - from.y}; }
};
