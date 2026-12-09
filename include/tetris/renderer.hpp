#pragma once

#include <string>
#include "piece.hpp"
#include "board.hpp"
#include "game.hpp"

#include <vector>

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
        std::vector<std::string> prev_frame;
        unsigned int scale = 2;
        bool rerender = true;
    };

    Size get_terminal_size();

    void initialize_renderer(Renderer &renderer, Size frame_size);

    void render(Renderer &renderer, const Game &game);
}