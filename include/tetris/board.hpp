#pragma once

#include <vector>
#include "tetris/piece.hpp"

namespace tetris
{
    struct Board {
        unsigned int width;
        unsigned int height;
        std::vector<char> cells;
    };

    bool can_place(const Board& board, const Piece& piece);

    void place_piece(Board& board, const Piece& piece);

    int clear_lines(Board& board);
}