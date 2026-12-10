#include "tetris/renderer.hpp"
#include "tetris/piece.hpp"

#include <Windows.h>
#include <string>
#include <iostream>

#define COLOR_RED "\033[31m"
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_BLUE "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN "\033[36m"
#define COLOR_WHITE "\033[37m"
#define COLOR_RESET "\033[0m"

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
        if (!SetConsoleOutputCP(CP_UTF8))
            std::cerr << "Warning: failed to set console output to UTF-8.\n";

        renderer.size = frame_size;
        renderer.rerender = true;
        renderer.prev_frame = std::vector<std::string>(
            (frame_size.height - 1) * (frame_size.width + 1) + frame_size.width, " ");
    }

    // Helper
    std::string get_block_color(PieceType piece_type)
    {
        switch (piece_type)
        {
        case PieceType::I:
            return COLOR_CYAN;
        case PieceType::O:
            return COLOR_YELLOW;
        case PieceType::T:
            return COLOR_MAGENTA;
        case PieceType::S:
            return COLOR_GREEN;
        case PieceType::Z:
            return COLOR_RED;
        case PieceType::J:
            return COLOR_BLUE;
        case PieceType::L:
            return COLOR_WHITE;
        default:
            return COLOR_RESET;
        }
    }

    // Helper
    std::vector<std::string> construct_frame(Size size, const Game &game)
    {
        auto scale = game.scale;
        const Piece falling = game.state == GameState::Running || game.state == GameState::Paused ? game.curr_piece : Piece{};
        std::vector<std::string> frame;
        frame.reserve(static_cast<size_t>(size.height) * (size.width + 1));

        for (int row = 0; row < size.height; row++)
        {
            for (int col = 0; col < size.width; col++)
            {
                /* Board boarder */
                if (row == 0 && col == 0)
                    frame.push_back("╭");
                else if (row == 0 && col == 2 * scale * game.board.width + 1)
                    frame.push_back("╮");
                else if (row == scale * game.board.height + 1 && col == 0)
                    frame.push_back("╰");
                else if (row == scale * game.board.height + 1 && col == 2 * scale * game.board.width + 1)
                    frame.push_back("╯");
                else if (row <= scale * game.board.height + 1 && (col == 0 || col == 2 * scale * game.board.width + 1))
                    frame.push_back("│");
                else if (col <= 2 * scale * game.board.width + 1 && (row == 0 || row == scale * game.board.height + 1))
                    frame.push_back("─");

                /* UI */
                else if (col == 2 * scale * game.board.width + 4 && row == scale * game.board.height - 2 && (game.state == GameState::GameOver || game.state == GameState::Paused))
                {
                    std::string msg;
                    if (game.state == GameState::GameOver)
                        msg = "GAMEOVER!";
                    else if (game.state == GameState::Paused)
                        msg = "PAUSED!";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }

                // Title
                else if (col == 2 * scale * game.board.width + 4 && row == 0)
                {
                    std::string msg = " _____    _        _     ";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }
                else if (col == 2 * scale * game.board.width + 4 && row == 1)
                {
                    std::string msg = "|_   _|__| |_ _ __(_)___ ";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }
                else if (col == 2 * scale * game.board.width + 4 && row == 2)
                {
                    std::string msg = "  | |/ _ \\ __| '__| / __|";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }
                else if (col == 2 * scale * game.board.width + 4 && row == 3)
                {
                    std::string msg = "  | |  __/ |_| |  | \\__ \\";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }
                else if (col == 2 * scale * game.board.width + 4 && row == 4)
                {
                    std::string msg = "  |_|\\___|\\__|_|  |_|___/";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }

                // Controls
                else if (col == 2 * scale * game.board.width + 4 && row == 10)
                {
                    std::string msg = "CONTROLS:";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }
                else if (col == 2 * scale * game.board.width + 8 && row == 11)
                {
                    std::string msg = "Left/Right:        A/D";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }
                else if (col == 2 * scale * game.board.width + 8 && row == 12)
                {
                    std::string msg = "Rotate:              W";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }
                else if (col == 2 * scale * game.board.width + 8 && row == 13)
                {
                    std::string msg = "Speed Up:            S";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }
                else if (col == 2 * scale * game.board.width + 8 && row == 14)
                {
                    std::string msg = "Drop:            SPACE";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }
                else if (col == 2 * scale * game.board.width + 8 && row == 15)
                {
                    std::string msg = "Pause/Unpause:       P";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }
                else if (col == 2 * scale * game.board.width + 8 && row == 16)
                {
                    std::string msg = "Scale:             +/-";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }
                else if (col == 2 * scale * game.board.width + 8 && row == 17)
                {
                    std::string msg = "Restart:             R";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }
                else if (col == 2 * scale * game.board.width + 8 && row == 18)
                {
                    std::string msg = "Quit:                X";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }

                // Stats
                else if (col == 2 * scale * game.board.width + 4 && row == 20)
                {
                    std::string msg = "STATS:";
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }
                else if (col == 2 * scale * game.board.width + 8 && row == 21)
                {
                    std::string msg = "Score:               " + std::to_string(game.score);
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }
                else if (col == 2 * scale * game.board.width + 8 && row == 22)
                {
                    std::string msg = "Lines Cleared:       " + std::to_string(game.lines_cleared);
                    for (const char ch : msg)
                        frame.push_back(std::string(1, ch));
                    col += msg.length() - 1;
                }

                /* Board content */
                else if (row <=  scale * game.board.height && col <= 2 * scale * game.board.width)
                {
                    int b_row = (row - 1) / scale;
                    int b_col = (col - 1) / (2 * scale);
                    unsigned int b_idx = b_row * game.board.width + b_col;

                    bool is_falling = false;
                    if (b_row >= falling.y &&
                        b_row < falling.y + PIECE_SIZE &&
                        b_col >= falling.x &&
                        b_col < falling.x + PIECE_SIZE)
                    {
                        int p_row = b_row - falling.y;
                        int p_col = b_col - falling.x;
                        is_falling = falling.shape[p_row][p_col] == 1;
                    }

                    if (is_falling)
                        frame.push_back(get_block_color(falling.type) + "█" + COLOR_RESET);
                    else if (b_idx < game.board.cells.size() && game.board.cells[b_idx].is_filled)
                        frame.push_back(get_block_color(game.board.cells[b_idx].type) + "█" + COLOR_RESET);
                    else
                        frame.push_back(col % 2 == 0 ? "." : " ");
                }

                else
                    frame.push_back(" ");
            }

            if (row + 1 < size.height)
                frame.push_back("\n");
        }

        return frame;
    }

    void render(Renderer &renderer, const Game &game)
    {
        std::vector<std::string> curr_frame = construct_frame(renderer.size, game);

        // Render frame where changed
        if (renderer.rerender)
        {
            std::string curr_frame_str;
            for (const auto &line : curr_frame)
                curr_frame_str += line;
            std::cout << "\033[2J\033[H" << curr_frame_str << std::flush;

            renderer.prev_frame = curr_frame;
            renderer.rerender = false;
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

    void hide_cursor() {
        std::cout << "\x1b[?25l" << std::flush;
    }

    void show_cursor() {
        std::cout << "\x1b[?25h" << std::flush;
    }
} // namespace tetris
