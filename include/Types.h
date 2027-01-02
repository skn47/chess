#pragma once

#include <cstdlib>
#include <utility>

inline constexpr std::size_t BOARD_ROWS = 8, BOARD_COLS = 8;

enum class GameState {
    ONGOING, WHITE_WINS_CHECKMATE, BLACK_WINS_CHECKMATE, DRAW_STALEMATE, DRAW_INSUFFICIENT_MATERIAL, DRAW_FIFTY_MOVE_RULE, DRAW_THREEFOLD_REPETITION, // managed by board
    WHITE_WINS_TIMEOUT, BLACK_WINS_TIMEOUT, WHITE_WINS_RESIGNATION, BLACK_WINS_RESIGNATION, DRAW_AGREEMENT, DRAW_TIMEOUT_VS_INSUFFICIENT_MATERIAL // higher level managed by game
};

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
