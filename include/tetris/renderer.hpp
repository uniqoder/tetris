#pragma once

#include <vector>
#include "piece.hpp"
#include "board.hpp"

namespace tetris
{
    struct TerminalSize
    {
        unsigned int width;
        unsigned int height;
    };

    struct Frame
    {
        unsigned int width;
        unsigned int height;
        std::vector<char> cells;
    };

    struct Renderer
    {
        Frame prev_frame;
        Frame curr_frame;
        bool first_render = true;
    };

    TerminalSize get_terminal_size();

    void initialize_renderer(Renderer &renderer);

    void render(Renderer &renderer, const Board &board, const Piece &falling_piece);
}