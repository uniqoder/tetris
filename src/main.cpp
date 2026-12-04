#include "tetris/input.hpp"
#include "tetris/renderer.hpp"
#include "tetris/game.hpp"

int main() {
    auto terminal_size = tetris::get_terminal_size();

    tetris::Renderer renderer;
    tetris::initialize_renderer(renderer, terminal_size);

    tetris::Game game;
    tetris::initialize_game(game, terminal_size.width / 3, terminal_size.height - 2);

    while (game.state == tetris::GameState::Running) {
        auto action = tetris::get_input();

        tetris::handle_input(game, action);

        tetris::update_game(game);

        tetris::render(renderer, game.board, game.curr_piece);
    }

    return 0;
}