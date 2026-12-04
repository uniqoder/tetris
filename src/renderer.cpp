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
        std::cout << ("\033[" + std::to_string(y) + ";" + std::to_string(x) + "H");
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
        renderer.prev_frame = std::string(frame_size.height * frame_size.width, ' ');
    }

    // Helper
    std::string construct_frame(Size size, const Board &board, const Piece &falling_piece)
    {
        std::string frame;
        for (int row = 0; row < size.height; row++)
        {
            for (int col = 0; col < size.width; col++)
            {
                if (row == 0 || row == board.height || col == 0 || col == board.width)
                {
                    frame.push_back('#');
                }
                else if (row - 1 < board.height && col - 1 < board.width)
                {
                    int b_idx = row * board.width + col;
                    for (int p_row = 0; p_row < PIECE_SIZE; p_row++)
                    {
                        for (int p_col = 0; p_col < PIECE_SIZE; p_col++)
                        {
                            int b_row = falling_piece.y + p_row;
                            int b_col = falling_piece.x + p_col;

                            if ((row == b_row && col == b_col) || board.cells[b_idx] == 1)
                                frame.push_back('0');
                            else
                                frame.push_back('.');
                        }
                    }
                }
                else
                {
                    frame.push_back(' ');
                }
            }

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

            renderer.first_render = false;
            return;
        }

        for (int row = 0; row < renderer.size.height; row++)
        {
            for (int col = 0; col < renderer.size.width + 1; col++) // +1 for the newline
            {
                int r_idx = row * renderer.size.width + col;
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
} // namespace tetris
