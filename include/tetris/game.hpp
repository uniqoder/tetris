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
        GameOver,
        Quitted
    };

    struct Game
    {
        Board board;
        Piece curr_piece;
        Piece next_piece;

        int score = 0;
        int lines_cleared = 0;

        GameState state = GameState::Uninitialized;
    };

    void initialize_game(Game &game, int width, int height);

    void handle_input(Game &game, InputAction action);

    void update_game(Game &game);
}