#include "tetris/renderer.hpp"
#include "tetris/piece.hpp"
#include "tetris/game.hpp"

#include <Windows.h>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

#define COLOR_RED "\033[31m"
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_BLUE "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN "\033[36m"
#define COLOR_WHITE "\033[37m"
#define COLOR_RESET "\033[0m"
#define COLOR_BRIGHT_BLACK "\033[90m"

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

    const char *get_block_glyph(RenderTheme theme, int col, int row, int cell_width)
    {
        switch (theme)
        {
        case RenderTheme::Seamless:
            return "█";
        case RenderTheme::Ascii:
            if (col == 0)
                return "[";
            if (col == cell_width - 1)
                return "]";
            return "=";
        case RenderTheme::Inset:
        default:
            if (col == cell_width - 1)
                return "▉";
            if (row == 0)
                return "▇";
            return "█";
        }
    }

    // Helper: defined in game.cpp
    void drop_piece(const Board &board, Piece &piece);

    // Helper
    bool is_piece_at(const Piece &piece, int x, int y)
    {
        if (y >= piece.y && y < piece.y + PIECE_SIZE &&
            x >= piece.x && x < piece.x + PIECE_SIZE)
        {
            int p_row = y - piece.y;
            int p_col = x - piece.x;
            return piece.shape[p_row][p_col] == 1;
        }
        return false;
    }

    void set_frame_cell(std::vector<std::string> &frame, Size size, int col, int row, const std::string &value)
    {
        if (col < 0 || row < 0 || col >= int(size.width) || row >= int(size.height))
            return;

        frame[size_t(row) * (size.width + 1) + col] = value;
    }

    void draw_text(std::vector<std::string> &frame, Size size, int col, int row, const std::string &text)
    {
        for (const char ch : text)
        {
            set_frame_cell(frame, size, col++, row, std::string(1, ch));
        }
    }

    void draw_board_border(std::vector<std::string> &frame, Size size,
                           int board_left, int board_right, int board_bottom)
    {
        set_frame_cell(frame, size, board_left, 0, "╭");
        set_frame_cell(frame, size, board_right + 1, 0, "╮");
        set_frame_cell(frame, size, board_left, board_bottom, "╰");
        set_frame_cell(frame, size, board_right + 1, board_bottom, "╯");

        for (int col = board_left + 1; col <= board_right; ++col)
        {
            set_frame_cell(frame, size, col, 0, "─");
            set_frame_cell(frame, size, col, board_bottom, "─");
        }

        for (int row = 1; row < board_bottom; ++row)
        {
            set_frame_cell(frame, size, board_left, row, "│");
            set_frame_cell(frame, size, board_right + 1, row, "│");
        }
    }

    void draw_box(std::vector<std::string> &frame, Size size,
                  int left, int top, int right, int bottom)
    {
        set_frame_cell(frame, size, left, top, "╭");
        set_frame_cell(frame, size, right, top, "╮");
        set_frame_cell(frame, size, left, bottom, "╰");
        set_frame_cell(frame, size, right, bottom, "╯");

        for (int col = left + 1; col < right; ++col)
        {
            set_frame_cell(frame, size, col, top, "─");
            set_frame_cell(frame, size, col, bottom, "─");
        }

        for (int row = top + 1; row < bottom; ++row)
        {
            set_frame_cell(frame, size, left, row, "│");
            set_frame_cell(frame, size, right, row, "│");
        }
    }

    void draw_game_status(std::vector<std::string> &frame, Size size,
                          const Game &game, int board_left, int board_right,
                          int board_bottom)
    {
        std::string message;
        if (game.state == GameState::GameOver)
            message = "GAME OVER";
        else if (game.state == GameState::Paused)
            message = "PAUSED";
        else
            return;

        const int sign_width = int(message.size()) + 4;
        const int sign_height = 3;
        const int board_inner_width = board_right - board_left;
        const int board_inner_height = board_bottom - 1;
        const int sign_left =
            board_left + 1 + (board_inner_width - sign_width) / 2;
        const int sign_top =
            1 + (board_inner_height - sign_height) / 2;
        const int sign_right = sign_left + sign_width - 1;
        const int sign_bottom = sign_top + sign_height - 1;

        for (int row = sign_top; row <= sign_bottom; ++row)
            for (int col = sign_left; col <= sign_right; ++col)
                set_frame_cell(frame, size, col, row, " ");

        draw_box(frame, size, sign_left, sign_top, sign_right, sign_bottom);
        draw_text(frame, size, sign_left + 2, sign_top + 1, message);
    }

    void draw_title(std::vector<std::string> &frame, Size size,
                    int panel_left, int panel_right)
    {
        const std::string title[] = {
            " _____    _        _     ",
            "|_   _|__| |_ _ __(_)___ ",
            "  | |/ _ \\ __| '__| / __|",
            "  | |  __/ |_| |  | \\__ \\",
            "  |_|\\___|\\__|_|  |_|___/"};

        for (int row = 0; row < 5; ++row)
        {
            const int title_left =
                panel_left + 1 + (panel_right - panel_left - 1 - int(title[row].size())) / 2;
            draw_text(frame, size, title_left, row, title[row]);
        }
    }

    void draw_next_piece(std::vector<std::string> &frame, Size size, const Game &game,
                         int panel_left, RenderTheme theme)
    {
        constexpr int preview_scale = 2;
        constexpr int preview_top = 6;
        constexpr int preview_bottom = 17;
        constexpr int piece_top = 8;
        constexpr int preview_width = 2 * preview_scale * PIECE_SIZE;
        const int preview_right = panel_left + 23;
        const int preview_left =
            panel_left + 1 + (preview_right - panel_left - 1 - preview_width) / 2;
        const bool uses_four_cell_pivot =
            game.next_piece.type == PieceType::I || game.next_piece.type == PieceType::O;
        const int preview_row_offset = uses_four_cell_pivot ? 0 : preview_scale / 2;
        const int preview_col_offset = uses_four_cell_pivot ? 0 : preview_scale;

        draw_box(frame, size, panel_left, preview_top, preview_right, preview_bottom);
        draw_text(frame, size, panel_left + 2, preview_top, "NEXT");

        for (int row = 0; row < preview_scale * PIECE_SIZE; ++row)
        {
            const int piece_row = row - preview_row_offset;
            if (piece_row < 0 || piece_row >= preview_scale * PIECE_SIZE)
                continue;

            for (int col = 0; col < preview_width; ++col)
            {
                const int piece_col_position = col - preview_col_offset;
                if (piece_col_position < 0 || piece_col_position >= preview_width)
                    continue;

                const int shape_row = piece_row / preview_scale;
                const int shape_col = piece_col_position / (2 * preview_scale);
                if (game.next_piece.shape[shape_row][shape_col] == 1)
                {
                    const char *block_glyph = get_block_glyph(
                        theme,
                        piece_col_position % (2 * preview_scale),
                        piece_row % preview_scale, 2 * preview_scale);
                    set_frame_cell(frame, size, preview_left + col, piece_top + row,
                                   get_block_color(game.next_piece.type) + block_glyph + COLOR_RESET);
                }
            }
        }
    }

    const char *get_theme_name(RenderTheme theme)
    {
        switch (theme)
        {
        case RenderTheme::Seamless:
            return "SEAMLESS";
        case RenderTheme::Ascii:
            return "ASCII";
        case RenderTheme::Inset:
        default:
            return "INSET";
        }
    }

    void draw_controls(std::vector<std::string> &frame, Size size, int panel_left)
    {
        const int panel_right = int(size.width) - 2;
        const int movement_right = panel_left + 27;
        const int options_left = panel_left + 30;
        draw_box(frame, size, panel_left, 19, movement_right, 29);
        draw_box(frame, size, options_left, 19, panel_right, 29);
        draw_text(frame, size, panel_left + 2, 19, "MOVEMENT");
        draw_text(frame, size, options_left + 2, 19, "OPTIONS");
        draw_text(frame, size, panel_left + 2, 21, "Move: A / D");
        draw_text(frame, size, panel_left + 2, 22, "Rotate: W");
        draw_text(frame, size, panel_left + 2, 23, "Soft drop: S");
        draw_text(frame, size, panel_left + 2, 24, "Hard drop: SPACE");
        draw_text(frame, size, panel_left + 2, 25, "Pause: P");
        draw_text(frame, size, panel_left + 2, 26, "Restart: R");
        draw_text(frame, size, panel_left + 2, 27, "Quit: X");
        draw_text(frame, size, options_left + 2, 21, "Theme: T");
        draw_text(frame, size, options_left + 2, 22, "Scale: + / -");
        draw_text(frame, size, options_left + 2, 23, "Speed: [ / ]");
    }

    void draw_stats(std::vector<std::string> &frame, Size size, const Game &game,
                    int panel_left, int panel_right, RenderTheme theme)
    {
        std::ostringstream speed_interval;
        speed_interval << std::fixed << std::setprecision(2)
                       << game.gravity_interval.count() << "s/row";

        const int stats_left = panel_left + 26;
        draw_box(frame, size, stats_left, 6, panel_right, 17);
        draw_text(frame, size, stats_left + 2, 6, "STATS");
        draw_text(frame, size, stats_left + 2, 8, "Score: " + std::to_string(game.score));
        draw_text(frame, size, stats_left + 2, 10, "Lines: " + std::to_string(game.lines_cleared));
        draw_text(frame, size, stats_left + 2, 12, "Speed: " + speed_interval.str());
        draw_text(frame, size, stats_left + 2, 14, "Theme: " + std::string(get_theme_name(theme)));
    }

    void draw_board_contents(std::vector<std::string> &frame, Size size, const Game &game,
                             int scale, int board_left, int board_right,
                             int board_bottom, RenderTheme theme)
    {
        Piece falling{};
        Piece ghost{};
        if (game.state == GameState::Running || game.state == GameState::Paused)
        {
            falling = game.curr_piece;
            ghost = game.curr_piece;
            drop_piece(game.board, ghost);
        }

        for (int row = 1; row < board_bottom; ++row)
        {
            for (int col = board_left + 1; col <= board_right; ++col)
            {
                int board_row = (row - 1) / scale;
                int board_col = (col - board_left - 1) / (2 * scale);
                size_t board_index = size_t(board_row) * game.board.width + board_col;
                std::string block_color;

                if (is_piece_at(falling, board_col, board_row))
                    block_color = get_block_color(falling.type);
                else if (is_piece_at(ghost, board_col, board_row))
                    block_color = COLOR_BRIGHT_BLACK;
                else if (board_index < game.board.cells.size() && game.board.cells[board_index].is_filled)
                    block_color = get_block_color(game.board.cells[board_index].type);

                if (!block_color.empty())
                {
                    const char *block_glyph = get_block_glyph(
                        theme, (col - board_left - 1) % (2 * scale),
                        (row - 1) % scale, 2 * scale);
                    set_frame_cell(frame, size, col, row,
                                   block_color + block_glyph + COLOR_RESET);
                }
                else
                    set_frame_cell(frame, size, col, row, col % 2 == 0 ? "." : " ");
            }
        }
    }

    std::vector<std::string> construct_frame(Size size, const Game &game, RenderTheme theme)
    {
        const int scale = game.scale;
        const int board_width = game.board.width;
        const int board_height = game.board.height;
        const int board_left = 1;
        const int board_right = board_left + 2 * scale * board_width;
        const int board_bottom = scale * board_height + 1;
        const int panel_left = board_right + 4;
        const int panel_right = int(size.width) - 2;

        std::vector<std::string> frame;
        frame.reserve(size_t(size.height) * (size.width + 1));
        for (unsigned int row = 0; row < size.height; ++row)
        {
            for (unsigned int col = 0; col < size.width; ++col)
                frame.emplace_back(" ");
            if (row + 1 < size.height)
                frame.emplace_back("\n");
        }

        draw_board_border(frame, size, board_left, board_right, board_bottom);
        draw_title(frame, size, panel_left, panel_right);
        draw_next_piece(frame, size, game, panel_left, theme);
        draw_stats(frame, size, game, panel_left, panel_right, theme);
        draw_controls(frame, size, panel_left);
        draw_board_contents(frame, size, game, scale, board_left, board_right,
                            board_bottom, theme);
        draw_game_status(frame, size, game, board_left, board_right, board_bottom);

        return frame;
    }

    void render(Renderer &renderer, const Game &game)
    {
        std::vector<std::string> curr_frame = construct_frame(renderer.size, game, renderer.theme);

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

    void cycle_theme(Renderer &renderer)
    {
        switch (renderer.theme)
        {
        case RenderTheme::Inset:
            renderer.theme = RenderTheme::Seamless;
            break;
        case RenderTheme::Seamless:
            renderer.theme = RenderTheme::Ascii;
            break;
        case RenderTheme::Ascii:
        default:
            renderer.theme = RenderTheme::Inset;
            break;
        }

        renderer.rerender = true;
    }

    void hide_cursor()
    {
        std::cout << "\x1b[?25l" << std::flush;
    }

    void show_cursor()
    {
        std::cout << "\x1b[?25h" << std::flush;
    }
} // namespace tetris
