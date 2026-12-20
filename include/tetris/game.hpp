#pragma once

#include "piece.hpp"
#include "board.hpp"
#include "input.hpp"

#include <chrono>

namespace tetris
{
    struct Size
    {
        unsigned int width;
        unsigned int height;
    };
    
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
        unsigned int scale;
        Piece curr_piece;
        Piece next_piece;

        int score = 0;
        int lines_cleared = 0;
        std::chrono::duration<double> gravity_elapsed;
        std::chrono::duration<double> gravity_interval{0.25};

        GameState state = GameState::Uninitialized;

        int high_score = 0;
        int total_lines_cleared = 0;
    };

    void initialize_game(Game &game, Size board_size, unsigned int scale = 2);

    // Returns whether or not to render the complete frame again after handling
    bool handle_input(Game &game, InputAction action);

    void update_game(Game &game);
}