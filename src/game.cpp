#include "tetris/game.hpp"
#include "tetris/piece.hpp"
#include "tetris/board.hpp"

#include <cstdlib>
#include <ctime>

namespace tetris
{
    int get_score(int total_lines_cleared, int lines);

    void initialize_game(Game &game, int width, int height) {
        srand(time(0));

        PieceType curr_piece_type = PieceType(rand() % (PieceType::L + 1));
        PieceType next_piece_type = PieceType(rand() % (PieceType::L + 1));
        game.curr_piece = create_piece(curr_piece_type, width / 2 - PIECE_SIZE / 2);
        game.next_piece = create_piece(next_piece_type, width / 2 - PIECE_SIZE / 2);

        game.board.width = width;
        game.board.height = height;
        game.board.cells.assign(height * width, 0);

        game.state = GameState::Running;
    }

    // Helper
    void drop_piece(Board &board, Piece piece) {
        while (true) {
            Piece next = piece;
            next.y++;

            if (!can_place(board, next))
                break;
            
            piece.y++;
        }

        place_piece(board, piece);
    }

    void handle_input(Game &game, InputAction action) {
        Piece next;

        switch (action)
        {
        case InputAction::MoveLeft:
            next = game.curr_piece;
            next.x -= 2;
            if (can_place(game.board, next)) {
                game.curr_piece.x -= 2;
            }
            break;
        case InputAction::MoveRight:
            next = game.curr_piece;
            next.x += 2;
            if (can_place(game.board, next)) {
                game.curr_piece.x += 2;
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
            int lines = clear_lines(game.board);
            game.score += get_score(game.lines_cleared, lines);
            game.lines_cleared += lines;
            game.curr_piece = game.next_piece;
            PieceType next_piece_type = PieceType(rand() % (PieceType::L + 1));
            game.next_piece = create_piece(next_piece_type, game.board.width / 2 - PIECE_SIZE / 2);
            if (!can_place(game.board, game.curr_piece)) {
                game.state = GameState::GameOver;
            }
            break;
        }
        case InputAction::Quit:
            game.state = GameState::Quitted;
        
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

    void update_game(Game &game) {
        // Handle falling piece
        Piece next = game.curr_piece;
        next.y++;

        if (!can_place(game.board, next)) { // Place it
            place_piece(game.board, game.curr_piece);
            game.curr_piece = game.next_piece;

            PieceType next_piece_type = PieceType(rand() % (PieceType::L + 1));
            game.next_piece = create_piece(next_piece_type, game.board.width / 2 - PIECE_SIZE / 2);

            // Check for gameover
            if (!can_place(game.board, game.curr_piece)) {
                game.state = GameState::GameOver;
                return;
            }
        } else { // Move it down
            game.curr_piece.y++;
        }

        int lines = clear_lines(game.board);
        game.score += get_score(game.lines_cleared, lines);
        game.lines_cleared += lines;
    }
} // namespace tetris
