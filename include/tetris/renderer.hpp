#pragma once

#include <string>
#include "piece.hpp"
#include "board.hpp"

namespace tetris
{
    struct Size
    {
        unsigned int width;
        unsigned int height;
    };

    struct Renderer
    {
        Size size;
        std::string prev_frame;
        bool first_render = true;
    };

    Size get_terminal_size();

    void initialize_renderer(Renderer &renderer, Size frame_size);

    void render(Renderer &renderer, const Board &board, const Piece &falling_piece);

    void render_game_over(Renderer &renderer, const Board &board);
}