#pragma once

#include <initializer_list>
#include <vector>

#include "Types.h"

class Board;

class Piece {
protected:
    PieceType type;
    bool color;

    /*
    void addRayDestinations(Pos from, std::initializer_list<std::pair<int,int>> dirs, std::vector<Pos>& out) const {
        for (auto [dx, dy] : dirs) {
            Pos cur{from.x + dx, from.y + dy};

            while (cur.inBounds()) {
                out.emplace_back(cur);

                cur.x += dx;
                cur.y += dy;
            }
        }
    }
    */

    void addDestinations(Pos from, bool isSliding, std::initializer_list<std::pair<int,int>> dirs, std::vector<Pos>& out) const {
        for (auto [dx, dy] : dirs) {
            Pos cur{from.x + dx, from.y + dy};

            while (cur.inBounds()) {
                out.emplace_back(cur);

                if (!isSliding) break;

                cur.x += dx;
                cur.y += dy;
            }
        }
    }

public:
    Piece(PieceType pieceType, bool startColor) : type(pieceType), color(startColor) {}

    virtual ~Piece() = default;

    virtual bool checkMoveGeometry(const Move& move) const = 0;
    virtual std::vector<Pos> getCandidateDestinations(Pos from) const = 0;

    bool getColor() const { return color; }
    PieceType getType() const { return type; }
};
