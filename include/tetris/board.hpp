#pragma once

#include <vector>
#include "tetris/piece.hpp"

namespace tetris
{
    struct Cell {
        bool is_filled = false;
        PieceType type;
    };

    struct Board {
        unsigned int width;
        unsigned int height;
        std::vector<Cell> cells;
    };

    bool can_place(const Board& board, const Piece& piece);

    void place_piece(Board& board, const Piece& piece);

    int clear_lines(Board& board);
}