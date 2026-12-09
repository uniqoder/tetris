#pragma once

#include "piece.hpp"
#include "board.hpp"
#include "input.hpp"

#include <chrono>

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

        int score;
        int lines_cleared;
        std::chrono::duration<double> gravity_elapsed;

        GameState state = GameState::Uninitialized;

        int high_score = 0;
        int total_lines_cleared = 0;
    };

    void initialize_game(Game &game, int width, int height);

    void handle_input(Game &game, InputAction action);

    void update_game(Game &game, std::chrono::duration<double> elapsed);
}