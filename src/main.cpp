#include "tetris/input.hpp"
#include "tetris/renderer.hpp"
#include "tetris/game.hpp"

#include <chrono>
#include <thread>

#define FPS 30

int main() {
    auto terminal_size = tetris::get_terminal_size();

    tetris::Game game;
    tetris::initialize_game(game, terminal_size.width / 3, terminal_size.height - 2);

    tetris::Renderer renderer;
    tetris::initialize_renderer(renderer, {
        game.board.width + 2,
        game.board.height + 2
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

            if (game.state == tetris::GameState::Running)
                tetris::update_game(game, delta_time);

            if (game.state == tetris::GameState::Running)
                tetris::render(renderer, game.board, game.curr_piece);
            else if (game.state == tetris::GameState::GameOver)
                tetris::render_game_over(renderer, game.board);
        } else if (action == tetris::InputAction::Quit) {
            game.state = tetris::GameState::Quitted;
        }

        auto frame_end = std::chrono::steady_clock::now();
        auto elapsed = frame_end - frame_start;

        if (elapsed < frame_duration)
            std::this_thread::sleep_for(frame_duration - elapsed);
    }

    return 0;
}