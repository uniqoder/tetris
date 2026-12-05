#pragma once

namespace tetris
{
    constexpr int PIECE_SIZE = 4;

    enum PieceType
    {
        I,
        O,
        T,
        S,
        Z,
        J,
        L
    };

    struct Piece
    {
        PieceType type;
        char shape[PIECE_SIZE][PIECE_SIZE];
        int x = 0;
        int y = 0;
    };

    Piece create_piece(PieceType type, int x = 0, int y = 0);

    void rotate_piece(Piece &piece);

    void move_piece(Piece &piece, int dx, int dy);
}