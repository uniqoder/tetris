#include "tetris/input.hpp"
#include "tetris/renderer.hpp"
#include "tetris/game.hpp"

#include <iostream>

#define MIN_ROWS 32
#define MIN_COLUMNS 100
#define MAX_SCALE 3

tetris::Size take_terminal_size();
bool handle_terminal_resizing(tetris::Size &terminal_size, tetris::Renderer &renderer);

int main()
{
    auto terminal_size = take_terminal_size();
    if (terminal_size.width == 0 || terminal_size.height == 0)
        return 1;

    unsigned int scale = 2;
    tetris::Size board_size = {18, 30};
    tetris::Game game;
    tetris::initialize_game(game, board_size, scale);

    tetris::Renderer renderer;
    tetris::initialize_renderer(renderer, terminal_size);
    tetris::hide_cursor();

    // State
    bool invalid_size = false;

    // Game loop
    while (game.state != tetris::GameState::Quitted)
    {
        // Handle terminal resizing
        if (!handle_terminal_resizing(terminal_size, renderer))
        {
            invalid_size = true;
            break;
        }

        auto action = tetris::get_input();
        if (tetris::handle_input(game, action))
            renderer.rerender = true;
        if (action == tetris::InputAction::CycleTheme)
            tetris::cycle_theme(renderer);

        if (game.state == tetris::GameState::Running)
            tetris::update_game(game);

        if (action == tetris::InputAction::ScaleUp && scale < MAX_SCALE)
        {
            scale++;
            tetris::initialize_game(game, board_size, scale);
            tetris::initialize_renderer(renderer, terminal_size);
        }
        else if (action == tetris::InputAction::ScaleDown && scale > 1)
        {
            scale--;
            tetris::initialize_game(game, board_size, scale);
            tetris::initialize_renderer(renderer, terminal_size);
        }

        tetris::render(renderer, game);
    }

    // Clear screen and print stats
    std::string invalid_size_msg = "Terminal must have " + std::to_string(MIN_ROWS) + " rows and " + std::to_string(MIN_COLUMNS) + " columns.\n";

    std::cout << "\033[2J\033[H"
              << (invalid_size ? invalid_size_msg : "")
              << "Stats:\n"
              << "  Highest Score: " << game.high_score << "\n"
              << "  Total Lines Cleared: " << game.total_lines_cleared << "\n";
    tetris::show_cursor();

    return 0;
}

tetris::Size take_terminal_size()
{
    auto size = tetris::get_terminal_size();

    if (size.height < MIN_ROWS)
    {
        std::cout << "Terminal must have atleast " << MIN_ROWS << " rows.\nYour terminal has " << size.height << " rows.\n";
        return {};
    }
    if (size.width < MIN_COLUMNS)
    {
        std::cout << "Terminal must have atleast " << MIN_COLUMNS << " columns.\nYour terminal has " << size.width << " columns.\n";
        return {};
    }

    return size;
}

bool handle_terminal_resizing(tetris::Size &terminal_size, tetris::Renderer &renderer)
{
    auto new_size = take_terminal_size();
    if (new_size.width == 0 || new_size.height == 0)
    {
        terminal_size = new_size;
        return false;
    }
    else if (terminal_size.width != new_size.width || terminal_size.height != new_size.height)
    {
        terminal_size = new_size;
        tetris::initialize_renderer(renderer, new_size);
    }

    return true;
}