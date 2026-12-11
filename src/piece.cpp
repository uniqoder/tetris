#include "tetris/piece.hpp"

namespace tetris
{
    constexpr char SHAPE_I[PIECE_SIZE][PIECE_SIZE] = {
        {0, 0, 0, 0},
        {1, 1, 1, 1},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
    };

    constexpr char SHAPE_O[PIECE_SIZE][PIECE_SIZE] = {
        {0, 0, 0, 0},
        {0, 1, 1, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0},
    };

    constexpr char SHAPE_T[PIECE_SIZE][PIECE_SIZE] = {
        {0, 1, 0, 0},
        {1, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
    };

    constexpr char SHAPE_S[PIECE_SIZE][PIECE_SIZE] = {
        {0, 1, 1, 0},
        {1, 1, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
    };

    constexpr char SHAPE_Z[PIECE_SIZE][PIECE_SIZE] = {
        {1, 1, 0, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
    };

    constexpr char SHAPE_L[PIECE_SIZE][PIECE_SIZE] = {
        {0, 0, 1, 0},
        {1, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
    };

    constexpr char SHAPE_J[PIECE_SIZE][PIECE_SIZE] = {
        {1, 0, 0, 0},
        {1, 1, 1, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
    };

    // Helper
    void copy_piece_shape(char to[PIECE_SIZE][PIECE_SIZE], const char from[PIECE_SIZE][PIECE_SIZE])
    {
        for (int row = 0; row < PIECE_SIZE; row++)
        {
            for (int col = 0; col < PIECE_SIZE; col++)
            {
                to[row][col] = from[row][col];
            }
        }
    }

    Piece create_piece(PieceType type, int x, int y)
    {
        Piece piece;
        piece.type = type;
        piece.x = x;
        piece.y = y;

        switch (piece.type)
        {
        case PieceType::I:
            copy_piece_shape(piece.shape, SHAPE_I);
            break;
        case PieceType::J:
            copy_piece_shape(piece.shape, SHAPE_J);
            break;
        case PieceType::L:
            copy_piece_shape(piece.shape, SHAPE_L);
            break;
        case PieceType::O:
            copy_piece_shape(piece.shape, SHAPE_O);
            break;
        case PieceType::S:
            copy_piece_shape(piece.shape, SHAPE_S);
            break;
        case PieceType::Z:
            copy_piece_shape(piece.shape, SHAPE_Z);
            break;
        case PieceType::T:
            copy_piece_shape(piece.shape, SHAPE_T);
            break;
        default:
            break;
        }

        return piece;
    }

    void rotate_piece(Piece &piece)
    {
        const int rotation_size = piece.type == PieceType::I || piece.type == PieceType::O
                                     ? PIECE_SIZE
                                     : PIECE_SIZE - 1;

        // Transpose
        for (int row = 0; row < rotation_size; row++)
        {
            for (int col = row + 1; col < rotation_size; col++)
            {
                int temp = piece.shape[row][col];
                piece.shape[row][col] = piece.shape[col][row];
                piece.shape[col][row] = temp;
            }
        }

        // Reverse each row
        for (int row = 0; row < rotation_size; row++)
        {
            for (int col = 0; col < rotation_size / 2; col++)
            {
                int temp = piece.shape[row][col];
                piece.shape[row][col] = piece.shape[row][rotation_size - 1 - col];
                piece.shape[row][rotation_size - 1 - col] = temp;
            }
        }
    }

    void move_piece(Piece &piece, int dx, int dy)
    {
        piece.x += dx;
        piece.y += dy;
    }
} // namespace tetris
