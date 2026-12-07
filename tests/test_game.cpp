#include "game.hpp"

#include <cassert>

namespace {

void player_turns_and_occupied_cells() {
    tic_tac_toe::Game game;
    assert(game.current_player() == 'X');
    game.play_move(0);
    assert(game.board()[0] == 'X');
    assert(game.current_player() == 'O');

    bool occupied_rejected = false;
    try {
        game.play_move(0);
    } catch (const tic_tac_toe::InvalidMove&) {
        occupied_rejected = true;
    }
    assert(occupied_rejected);
    assert(game.current_player() == 'O');
}

void every_win_line_is_detected() {
    const std::size_t lines[][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6},
    };
    for (const auto& line : lines) {
        tic_tac_toe::Game game;
        std::size_t blockers[2]{};
        std::size_t blocker_count = 0;
        for (std::size_t cell = 0; cell < 9 && blocker_count < 2; ++cell) {
            if (cell != line[0] && cell != line[1] && cell != line[2]) {
                blockers[blocker_count++] = cell;
            }
        }
        game.play_move(line[0]);
        game.play_move(blockers[0]);
        game.play_move(line[1]);
        game.play_move(blockers[1]);
        game.play_move(line[2]);
        assert(game.winner() == 'X');
        assert(game.is_over());
        const char winning_player = game.current_player();
        bool move_after_win_rejected = false;
        try {
            game.play_move(8);
        } catch (const tic_tac_toe::InvalidMove&) {
            move_after_win_rejected = true;
        }
        assert(move_after_win_rejected);
        assert(game.current_player() == winning_player);
    }
}

void draw_and_reset() {
    tic_tac_toe::Game game;
    const std::size_t moves[] = {0, 1, 2, 4, 3, 5, 7, 6, 8};
    for (const auto move : moves) {
        game.play_move(move);
    }
    assert(game.winner() == ' ');
    assert(game.is_draw());
    assert(game.is_over());

    game.reset();
    assert(!game.is_over());
    assert(game.current_player() == 'X');
    for (const auto cell : game.board()) {
        assert(cell == ' ');
    }
}

void out_of_range_move_is_rejected() {
    tic_tac_toe::Game game;
    bool rejected = false;
    try {
        game.play_move(9);
    } catch (const tic_tac_toe::InvalidMove&) {
        rejected = true;
    }
    assert(rejected);
}

}  // namespace

int main() {
    player_turns_and_occupied_cells();
    every_win_line_is_detected();
    draw_and_reset();
    out_of_range_move_is_rejected();
}
