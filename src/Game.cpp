#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

#include "Game.h"
#include "Board.h"
#include "Types.h"

namespace game {
    namespace {
        constexpr const char* PIECE_SYMBOLS[2][6] = {
            // black
            { "♟", "♜", "♞", "♝", "♛", "♚" },
            // white
            { "♙", "♖", "♘", "♗", "♕", "♔" }
        };

        const char* getSymbol(const Piece& piece) {
            std::size_t colorIdx = piece.getColor();
            std::size_t typeIdx = static_cast<std::size_t>(piece.getType());

            return PIECE_SYMBOLS[colorIdx][typeIdx];
        }

        void render(const Board& board) {
            std::cout << "\033[2J\033[H";   // clear screen

            std::cout << "    a  b  c  d  e  f  g  h\n";
            std::cout << "  +------------------------+\n";

            for (int y = 7; y >= 0; --y) {
                std::size_t rank = y + 1;

                std::cout << rank << " |";

                for (int x = 0; x < 8; ++x) {
                    bool isLightSquare = (x + y) & 1;

                    // ?
                    const char* bgColor = isLightSquare ? "\033[47;30m" : "\033[100;97m";

                    const Piece* p = board.getPiece({static_cast<std::size_t>(x), static_cast<std::size_t>(y)});
                    const char* symbol = p ? getSymbol(*p) : " ";

                    // ?
                    std::cout << bgColor << " " << symbol << " \033[0m";
                }

                std::cout << "| " << rank << "\n";
            }

            std::cout << "  +------------------------+\n";
            std::cout << "    a  b  c  d  e  f  g  h\n\n";
        }

        bool parsePos(const std::string& token, Pos& out) {
            if (token.size() != 2) return false;

            char file = static_cast<char>(std::tolower(static_cast<unsigned char>(token[0])));
            char rank = token[1];

            if (file < 'a' || file > 'h' || rank < '1' || rank > '8') {
                return false;
            }

            out.x = static_cast<std::size_t>(file - 'a');
            out.y = static_cast<std::size_t>(rank - '1');

            return true;
        }

        bool processTurn(Board& board, bool turn) {
            std::string line;

            while (true) {
                std::cout << (turn ? "White" : "Black") << "'s move (e.g., e2 e4): ";

                if (!std::getline(std::cin, line)) {
                    return false;
                }

                if (line == "quit" || line == "exit") {
                    return false;
                }

                std::istringstream iss(line);
                std::string fromStr, toStr, extra;
                Pos from, to;

                if (!(iss >> fromStr >> toStr) || (iss >> extra)) {
                    std::cout << "Invalid format. Enter two squares separated by a space (e.g., e2 e4).\n";
                    continue;
                }

                if (!parsePos(fromStr, from) || !parsePos(toStr, to)) {
                    std::cout << "Invalid coordinates. Use files a-h and ranks 1-8.\n";
                    continue;
                }

                if (board.attemptMove({from, to}, turn)) {
                    return true;
                }

                std::cout << "Illegal move. Try again.\n";
            }
        }
    }

    void run() {
        Board board;
        bool turn = 1;
        GameState state = GameState::ONGOING;

        while (state == GameState::ONGOING) {
            render(board);

            state = board.getGamestate(turn);
            if (state != GameState::ONGOING) {
                break;
            }

            if (!processTurn(board, turn)) {
                break;
            }

            turn ^= 1;
        }
    }
}
