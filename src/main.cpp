#include "tetris/input.hpp"
#include "tetris/renderer.hpp"
#include "tetris/game.hpp"

#include <iostream>
#include <chrono>
#include <thread>

#define FPS 30

int main() {
    auto terminal_size = tetris::get_terminal_size();

    if (terminal_size.height < 27) {
        std::cout << "Terminal must have atleast 27 rows. Your terminal has " << terminal_size.height << " rows.\n";
        return 1;
    }
    if (terminal_size.width < 65) {
        std::cout << "Terminal must have atleast 65 columns. Your terminal has " << terminal_size.width << " columns.\n";
        return 1;
    }

    tetris::Size board_size = {30, 25};
    tetris::Game game;
    tetris::initialize_game(game, board_size.width, board_size.height);

    tetris::Renderer renderer;
    tetris::initialize_renderer(renderer, {
        terminal_size.width,
        terminal_size.height
    });

    // Frame limiting
    const auto frame_duration = std::chrono::duration<double>(1.0 / FPS);
    auto previous_frame = std::chrono::steady_clock::now();

    while (game.state != tetris::GameState::Quitted) {
        auto frame_start = std::chrono::steady_clock::now();
        auto delta_time = std::chrono::duration<double>(frame_start - previous_frame);
        previous_frame = frame_start;

        auto action = tetris::get_input();

        if (game.state == tetris::GameState::Running) {

            tetris::handle_input(game, action);

            tetris::update_game(game, delta_time);

        }
        
        if (action == tetris::InputAction::Quit) {
            game.state = tetris::GameState::Quitted;
        } else if (action == tetris::InputAction::Restart) {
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
    std::cout << "\033[2J\033[H"
              << "Stats:\n"
              << "  Score: " << game.score << "\n"
              << "  Lines Cleared: " << game.lines_cleared << "\n"
              << std::flush;

    return 0;
}