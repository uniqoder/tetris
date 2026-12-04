#pragma once

#include "piece.hpp"
#include "board.hpp"
#include "input.hpp"

namespace tetris
{
    enum class GameState
    {
        Uninitialized,
        Running,
        Paused,
        Quitted
    };

    struct Game
    {
        Board Board;
        Piece curr_piece;
        Piece next_piece;

        int score = 0;
        int lines_cleared = 0;

        GameState state;
    };

    void initialize_game(Game &game);

    void spawn_piece(Game &game);

    void handle_input(Game &game, InputAction action);

    void update_game(Game &game);
}