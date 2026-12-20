#pragma once

#include <string>
#include "piece.hpp"
#include "board.hpp"
#include "game.hpp"

#include <vector>

namespace tetris
{
    enum class RenderTheme
    {
        Inset,
        Seamless,
        Ascii
    };

    struct Renderer
    {
        Size size;
        std::vector<std::string> prev_frame;
        unsigned int scale = 2;
        RenderTheme theme = RenderTheme::Inset;
        bool rerender = true;
    };

    Size get_terminal_size();

    void initialize_renderer(Renderer &renderer, Size frame_size);

    void cycle_theme(Renderer &renderer);

    void render(Renderer &renderer, const Game &game);

    void hide_cursor();
    void show_cursor();
}