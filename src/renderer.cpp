#include "tetris/renderer.hpp"
#include "tetris/piece.hpp"

#include <Windows.h>
#include <string>
#include <iostream>

namespace tetris
{
    // Helper
    void gotoxy(int x, int y)
    {
        std::cout << ("\033[" + std::to_string(y + 1) + ";" + std::to_string(x + 1) + "H");
    }

    Size get_terminal_size()
    {
        CONSOLE_SCREEN_BUFFER_INFO info;
        GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);

        unsigned int width = info.srWindow.Right - info.srWindow.Left + 1;
        unsigned int height = info.srWindow.Bottom - info.srWindow.Top + 1;
        return Size{width, height};
    }

    void initialize_renderer(Renderer &renderer, Size frame_size)
    {
        renderer.size = frame_size;
        renderer.prev_frame = std::string(
            (frame_size.height - 1) * (frame_size.width + 1) + frame_size.width, ' ');
    }

    // Helper
    std::string construct_frame(Size size, const Board &board, const Piece &falling_piece)
    {
        std::string frame;
        frame.reserve(static_cast<size_t>(size.height) * (static_cast<size_t>(size.width) + 1));

        for (int row = 0; row < size.height; row++)
        {
            for (int col = 0; col < size.width; col++)
            {
                if (row == 0 || row == board.height + 1 ||
                    col == 0 || col == board.width + 1)
                {
                    frame.push_back('#');
                }
                else
                {
                    int b_row = row - 1;
                    int b_col = col - 1;
                    unsigned int b_idx = b_row * board.width + b_col;

                    bool is_falling = false;
                    if (b_row >= falling_piece.y &&
                        b_row < falling_piece.y + PIECE_SIZE &&
                        b_col >= falling_piece.x &&
                        b_col < falling_piece.x + PIECE_SIZE)
                    {
                        int p_row = b_row - falling_piece.y;
                        int p_col = b_col - falling_piece.x;
                        is_falling = falling_piece.shape[p_row][p_col] == 1;
                    }

                    if (is_falling || (b_idx < board.cells.size() && board.cells[b_idx] == 1))
                        frame.push_back('0');
                    else
                        frame.push_back(' ');
                }
            }

            if (row + 1 < size.height)
                frame.push_back('\n');
        }

        return frame;
    }

    void render(Renderer &renderer, const Board &board, const Piece &falling_piece)
    {
        std::string curr_frame = construct_frame(renderer.size, board, falling_piece);

        // Render frame where changed
        if (renderer.first_render) {
            std::cout << "\033[2J\033[H" << curr_frame;
            std::flush(std::cout);

            renderer.prev_frame = curr_frame;
            renderer.first_render = false;
            return;
        }

        for (int row = 0; row < renderer.size.height; row++)
        {
            for (int col = 0; col < renderer.size.width; col++)
            {
                int r_idx = row * (renderer.size.width + 1) + col;
                if (curr_frame[r_idx] != renderer.prev_frame[r_idx])
                {
                    gotoxy(col, row);
                    std::cout << curr_frame[r_idx];
                }
            }
        }

        std::flush(std::cout);

        // Save the current frame
        renderer.prev_frame = curr_frame;
    }

    void render_game_over(Renderer &renderer, const Board &board)
    {
        Piece no_piece{};
        render(renderer, board, no_piece);
        gotoxy(renderer.size.width + 2, 0);
        std::cout << "GAME OVER - X TO QUIT" << std::flush;
    }
} // namespace tetris
