#include "tetris/piece.hpp"
#include "tetris/board.hpp"

#include <cstring>

namespace tetris
{
    bool can_place(const Board &board, const Piece &piece)
    {
        for (int row = 0; row < PIECE_SIZE; row++)
        {
            for (int col = 0; col < PIECE_SIZE; col++)
            {
                int b_row = piece.y + row;
                int b_col = piece.x + col;
                int b_idx = b_row * board.height + b_col;

                if (b_row < 0 || b_row >= board.height || b_col < 0 || b_col >= board.width)
                {
                    if (board.cells[b_idx] == 1)
                        return false;
                    continue;
                }

                if (piece.shape[row][col] == 1 && board.cells[b_idx] == 1)
                {
                    return false;
                }
            }
        }

        return true;
    }

    void place_piece(Board &board, const Piece &piece)
    {
        for (int row = 0; row < PIECE_SIZE; row++)
        {
            for (int col = 0; col < PIECE_SIZE; col++)
            {
                int b_row = piece.y + row;
                int b_col = piece.x + col;
                int b_idx = b_row * board.height + b_col;

                board.cells[b_idx] = piece.shape[row][col];
            }
        }
    }

    int clear_lines(Board &board)
    {
        int cleared = 0;

        for (int row = 0; row < PIECE_SIZE; row++)
        {
            bool is_filled = true;
            for (int col = 0; col < PIECE_SIZE; col++)
            {
                int b_idx = row * board.height + col;
                if (!board.cells[b_idx])
                    is_filled = false;
            }

            if (is_filled)
            {
                cleared++;
                memcpy(board.cells.data() + board.width, board.cells.data(), board.height * board.width - board.width);
            }
        }

        return cleared;
    }
} // namespace tetris
