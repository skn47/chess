#include "Board.h"
#include "Piece.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"
#include "Pawn.h"
#include "Types.h"

Board::Board() {
    // white
    (*this)({0, 0}) = std::make_unique<Rook>(PieceType::ROOK, 1);
    (*this)({1, 0}) = std::make_unique<Knight>(PieceType::KNIGHT, 1);
    (*this)({2, 0}) = std::make_unique<Bishop>(PieceType::BISHOP, 1);
    (*this)({3, 0}) = std::make_unique<Queen>(PieceType::QUEEN, 1);
    (*this)({4, 0}) = std::make_unique<King>(PieceType::KING, 1);
    (*this)({5, 0}) = std::make_unique<Bishop>(PieceType::BISHOP, 1);
    (*this)({6, 0}) = std::make_unique<Knight>(PieceType::KNIGHT, 1);
    (*this)({7, 0}) = std::make_unique<Rook>(PieceType::ROOK, 1);
    for (std::size_t x = 0; x < 8; ++x) {
        (*this)({x, 1}) = std::make_unique<Pawn>(PieceType::PAWN, 1);
    }

    // black
    (*this)({0, 7}) = std::make_unique<Rook>(PieceType::ROOK, 0);
    (*this)({1, 7}) = std::make_unique<Knight>(PieceType::KNIGHT, 0);
    (*this)({2, 7}) = std::make_unique<Bishop>(PieceType::BISHOP, 0);
    (*this)({3, 7}) = std::make_unique<Queen>(PieceType::QUEEN, 0);
    (*this)({4, 7}) = std::make_unique<King>(PieceType::KING, 0);
    (*this)({5, 7}) = std::make_unique<Bishop>(PieceType::BISHOP, 0);
    (*this)({6, 7}) = std::make_unique<Knight>(PieceType::KNIGHT, 0);
    (*this)({7, 7}) = std::make_unique<Rook>(PieceType::ROOK, 0);
    for (std::size_t x = 0; x < 8; ++x) {
        (*this)({x, 6}) = std::make_unique<Pawn>(PieceType::PAWN, 0);
    }

    kingPos[0] = {4, 7};
    kingPos[1] = {4, 0};
}

bool Board::pathIsClear(Pos from, Pos to) const {
    if (from == to) return true;

    int dx = (to.x > from.x) - (to.x < from.x);
    int dy = (to.y > from.y) - (to.y < from.y);

    Pos pos{from.x + static_cast<std::size_t>(dx), from.y + static_cast<std::size_t>(dy)};

    while (pos.inBounds() && pos != to) {
        if (getPiece(pos)) {
            return false;
        }

        pos.x += static_cast<std::size_t>(dx);
        pos.y += static_cast<std::size_t>(dy);
    }

    return true;
}

bool Board::isPseudoLegalMove(Move move, bool turn) const {
    if (!move.from.inBounds() || !move.to.inBounds()) return false;

    const Piece* fromPiece = (*this)(move.from).get();
    const Piece* toPiece = (*this)(move.to).get();

    if (!fromPiece || fromPiece->getColor() != turn) {
        return false;
    }
    if (toPiece && toPiece->getColor() == turn) {
        return false;
    }
    if (!fromPiece->checkMoveGeometry(move)) {
        return false;
    }

    PieceType type = fromPiece->getType();

    // come back to this
    if (type == PieceType::PAWN) {
        bool isDiagonal = (move.from.x != move.to.x);
        bool hasEnemy = (toPiece != nullptr);

        if (isDiagonal != hasEnemy) {
            return false;
        }
    }
    if (type != PieceType::KNIGHT && !pathIsClear(move.from, move.to)) {
        return false;
    }

    return true;
}

bool Board::isInCheck(bool turn) const {
    Pos curKingPos = kingPos[turn];
    bool enemyColor = !turn;

    for (std::size_t y = 0; y < 8; ++y) {
        for (std::size_t x = 0; x < 8; ++x) {
            Pos from{x, y};
            const Piece* piece = (*this)(from).get();

            if (piece && piece->getColor() == enemyColor && isPseudoLegalMove({from, curKingPos}, enemyColor)) {
                return true;
            }
        }
    }

    return false;
}

bool Board::isLegalMove(Move move, bool turn) const {
    if (!isPseudoLegalMove(move, turn)) return false;

    Pos oldKingPos = kingPos[turn];
    if ((*this)(move.from)->getType() == PieceType::KING) {
        kingPos[turn] = move.to;
    }

    std::unique_ptr<Piece> captured = std::move((*this)(move.to));
    (*this)(move.to) = std::move((*this)(move.from));

    bool selfInCheck = isInCheck(turn);

    (*this)(move.from) = std::move((*this)(move.to));
    (*this)(move.to) = std::move(captured);
    kingPos[turn] = oldKingPos;

    return !selfInCheck;
}

bool Board::attemptMove(Move move, bool turn) {
    if (!isLegalMove(move, turn)) {
        return false;
    }

    if ((*this)(move.from)->getType() == PieceType::KING) {
        kingPos[turn] = move.to;
    }

    bool pawnMove = getPiece(move.from)->getType() == PieceType::PAWN;
    bool capture = getPiece(move.to) != nullptr;

    (*this)(move.to) = std::move((*this)(move.from));

    if (pawnMove || capture) halfMoveClock = 0;
    else ++halfMoveClock;

    return true;
}

// wtf
bool Board::hasLegalMoves(bool turn) const {
    for (std::size_t y = 0; y < 8; ++y) {
        for (std::size_t x = 0; x < 8; ++x) {
            Pos from{x, y};
            const Piece* piece = getPiece(from);

            if (!piece || piece->getColor() != turn) continue;

            for (auto to : piece->getCandidateDestinations(from)) {
                Move move{from, to};

                if (isLegalMove(move, turn)) {
                    return true;
                }
            }
        }
    }

    return false;
}

// k v k, k+b v k, k+n v k, k+b v k+b, k+b v k+n
bool Board::isInsufficientMaterial() const {
    int whiteKnights = 0, blackKnights = 0;
    int whiteBishops = 0, blackBishops = 0;
    bool whiteBishopSquareColor = false, blackBishopSquareColor = false;

    for (std::size_t y = 0; y < 8; ++y) {
        for (std::size_t x = 0; x < 8; ++x) {
            const Piece* piece = getPiece({x, y});
            if (!piece) continue;

            PieceType type = piece->getType();

            if (type == PieceType::PAWN || type == PieceType::ROOK || type == PieceType::QUEEN) return false;

            bool isWhite = piece->getColor();

            if (type == PieceType::KNIGHT) {
                isWhite ? ++whiteKnights : ++blackKnights;
            }
            else if (type == PieceType::BISHOP) {
                if (isWhite) {
                    ++whiteBishops;
                    whiteBishopSquareColor = (x + y) % 2;
                }
                else {
                    ++blackBishops;
                    blackBishopSquareColor = (x + y) % 2;
                }
            }
        }
    }

    int totalMinors = whiteKnights + blackKnights + whiteBishops + blackBishops;

    // k v k or k + minor v k
    if (totalMinors <= 1) return true;

    if (totalMinors == 2 && whiteBishops == 1 && blackBishops == 1) {
        return whiteBishopSquareColor == blackBishopSquareColor;
    }

    return false;
}

// game state precedence: checkmate / stalemate > automatic rule based draws e.g. insufficient material, fifty move rule, threefold repitition, ongoing
GameState Board::getGamestate(bool turn) const {
    if (!hasLegalMoves(turn)) {
        if (!isInCheck(turn)) {
            return turn ? GameState::BLACK_WINS_CHECKMATE : GameState::WHITE_WINS_CHECKMATE;
        }

        return GameState::DRAW_STALEMATE;
    }

    if (isInsufficientMaterial()) {
        return GameState::DRAW_INSUFFICIENT_MATERIAL;
    }

    if (halfMoveClock >= 100) {
        return GameState::DRAW_FIFTY_MOVE_RULE;
    }

    return GameState::ONGOING;
}
