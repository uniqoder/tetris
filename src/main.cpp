#include "tetris/input.hpp"
#include "tetris/renderer.hpp"
#include "tetris/game.hpp"

#include <iostream>
#include <chrono>
#include <thread>

#define FPS 30
#define MIN_ROWS 32
#define MIN_COLUMNS 80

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

int main()
{
    auto terminal_size = take_terminal_size();
    if (terminal_size.width == 0 || terminal_size.height == 0)
    {
        return 1;
    }

    // Hide cursor
    std::cout << "\x1b[?25l" << std::flush;

    tetris::Size board_size = {10, 15};
    tetris::Game game;
    tetris::initialize_game(game, board_size.width, board_size.height);

    tetris::Renderer renderer;
    tetris::initialize_renderer(renderer, terminal_size);

    // Frame limiting
    const auto frame_duration = std::chrono::duration<double>(1.0 / FPS);
    auto previous_frame = std::chrono::steady_clock::now();

    // State
    bool invalid_size = false;

    // Game loop
    while (game.state != tetris::GameState::Quitted)
    {
        // Handle terminal resizing
        auto new_size = take_terminal_size();
        if (new_size.width == 0 || new_size.height == 0)
        {
            terminal_size = new_size;
            invalid_size = true;
            break;
        } else if (terminal_size.width != new_size.width || terminal_size.height != new_size.height)
        {
            terminal_size = new_size;
            tetris::initialize_renderer(renderer, new_size);
        }

        auto frame_start = std::chrono::steady_clock::now();
        auto delta_time = std::chrono::duration<double>(frame_start - previous_frame);
        previous_frame = frame_start;

        auto action = tetris::get_input();

        if (game.state == tetris::GameState::Running)
        {
            tetris::handle_input(game, action);
            tetris::update_game(game, delta_time);

            if (action == tetris::InputAction::TogglePause)
                game.state = tetris::GameState::Paused;
        }
        else if (action == tetris::InputAction::TogglePause && game.state == tetris::GameState::Paused)
            game.state = tetris::GameState::Running;

        if (action == tetris::InputAction::Quit)
        {
            tetris::initialize_game(game, board_size.width, board_size.height); // Reinitialize game once before quiting to handle hifh score
            game.state = tetris::GameState::Quitted;
        }
        else if (action == tetris::InputAction::Restart)
        {
            tetris::initialize_game(game, board_size.width, board_size.height);
            renderer.rerender = true;
        }

        tetris::render(renderer, game);

        auto frame_end = std::chrono::steady_clock::now();
        auto elapsed = frame_end - frame_start;

        if (elapsed < frame_duration)
            std::this_thread::sleep_for(frame_duration - elapsed);
    }

    // Clear screen and print stats
    std::string invalid_size_msg = "Terminal must have " + std::to_string(MIN_ROWS) + " rows and " + std::to_string(MIN_COLUMNS) + " columns.\n";

    std::cout << "\033[2J\033[H"
              << (invalid_size ? invalid_size_msg : "")
              << "Stats:\n"
              << "  Highest Score: " << game.high_score << "\n"
              << "  Total Lines Cleared: " << game.total_lines_cleared << "\n";
    
    // Show cursor
    std::cout << "\x1b[?25h" << std::flush;

    return 0;
}