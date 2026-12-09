#include "tetris/game.hpp"
#include "tetris/piece.hpp"
#include "tetris/board.hpp"

#include <cstdlib>
#include <ctime>

namespace tetris
{
    constexpr std::chrono::duration<double> gravity_interval{0.25};

    int get_score(int total_lines_cleared, int lines);

    void initialize_game(Game &game, int width, int height) {
        srand(time(0));

        PieceType curr_piece_type = PieceType(rand() % (PieceType::L + 1));
        PieceType next_piece_type = PieceType(rand() % (PieceType::L + 1));
        game.curr_piece = create_piece(curr_piece_type, width / 2 - PIECE_SIZE / 2);
        game.next_piece = create_piece(next_piece_type, width / 2 - PIECE_SIZE / 2);

        game.board.width = width;
        game.board.height = height;
        game.board.cells.assign(height * width, {false, PieceType::I});
        game.gravity_elapsed = std::chrono::duration<double>::zero();

        if (game.score >= game.high_score)
            game.high_score = game.score;
        game.total_lines_cleared += game.lines_cleared;
        
        game.score = 0;
        game.lines_cleared = 0;
        
        game.state = GameState::Running;
    }

    // Helper
    void drop_piece(const Board &board, Piece &piece) {
        while (true) {
            Piece next = piece;
            next.y++;

            if (!can_place(board, next))
                break;

            piece.y++;
        }
    }

    void lock_piece(Game &game) {
        place_piece(game.board, game.curr_piece);

        int lines = clear_lines(game.board);
        game.score += get_score(game.lines_cleared, lines);
        game.lines_cleared += lines;

        game.curr_piece = game.next_piece;
        PieceType next_piece_type = PieceType(rand() % (PieceType::L + 1));
        game.next_piece = create_piece(next_piece_type, game.board.width / 2 - PIECE_SIZE / 2);

        if (!can_place(game.board, game.curr_piece)) {
            game.state = GameState::GameOver;
        }
    }

    void handle_input(Game &game, InputAction action) {
        Piece next;

        switch (action)
        {
        case InputAction::MoveLeft:
            next = game.curr_piece;
            next.x--;
            if (can_place(game.board, next)) {
                game.curr_piece.x--;
            }
            break;
        case InputAction::MoveRight:
            next = game.curr_piece;
            next.x++;
            if (can_place(game.board, next)) {
                game.curr_piece.x++;
            }
            break;
        case InputAction::Rotate:
            next = game.curr_piece;
            rotate_piece(next);
            if (can_place(game.board, next)) {
                rotate_piece(game.curr_piece);
            }
            break;
        case InputAction::SpeedUp:
            next = game.curr_piece;
            next.y++;
            if (can_place(game.board, next)) {
                game.curr_piece.y++;
            }
            break;
        case InputAction::Drop: {
            drop_piece(game.board, game.curr_piece);
            game.gravity_elapsed = std::chrono::duration<double>::zero();
            lock_piece(game);
            break;
        }
        
        default:
            break;
        }
    }

    // Helper
    int get_score(int total_lines_cleared, int lines) {
        int level = 1 + (total_lines_cleared / 10);
        int base_points = 0;

        if (lines == 1)
            base_points = 40;
        else if (lines == 2)
            base_points = 100;
        else if (lines == 3)
            base_points = 300;
        else if (lines > 3)
            base_points = 1200;

        return base_points * level;
    }

    void update_game(Game &game, std::chrono::duration<double> elapsed) {
        game.gravity_elapsed += elapsed;
        if (game.gravity_elapsed < gravity_interval)
            return;

        game.gravity_elapsed = std::chrono::duration<double>::zero();

        // Handle falling piece
        Piece next = game.curr_piece;
        next.y++;

        if (!can_place(game.board, next)) { // Place it
            lock_piece(game);
        } else { // Move it down
            game.curr_piece.y++;
        }
    }
} // namespace tetris
