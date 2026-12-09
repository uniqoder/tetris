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

                if (b_row < 0 || b_row >= board.height || b_col < 0 || b_col >= board.width)
                {
                    if (piece.shape[row][col] == 1)
                        return false;
                    continue;
                }

                int b_idx = b_row * board.width + b_col;
                if (piece.shape[row][col] == 1 && board.cells[b_idx].is_filled)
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

                if (b_row >= 0 && b_row < board.height &&
                    b_col >= 0 && b_col < board.width &&
                    piece.shape[row][col] == 1)
                {
                    int b_idx = b_row * board.width + b_col;
                    board.cells[b_idx].is_filled = true;
                    board.cells[b_idx].type = piece.type;
                }
            }
        }
    }

    int clear_lines(Board &board)
    {
        int cleared = 0;

        for (int row = board.height - 1; row >= 0; row--)
        {
            bool is_filled = true;
            for (unsigned int col = 0; col < board.width; col++)
            {
                unsigned int b_idx = row * board.width + col;
                if (!board.cells[b_idx].is_filled)
                    is_filled = false;
            }

            if (is_filled)
            {
                cleared++;
                for (int move_row = row; move_row > 0; move_row--)
                {
                    unsigned int width = board.width;
                    Cell *destination = board.cells.data() + move_row * width;
                    Cell *source = board.cells.data() + (move_row - 1) * width;
                    memmove(destination, source, width * sizeof(Cell));
                }
                std::memset(board.cells.data(), 0, board.width * sizeof(Cell));
                row++;
            }
        }

        return cleared;
    }
} // namespace tetris
