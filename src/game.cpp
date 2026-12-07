#include "game.hpp"

#include <algorithm>

namespace tic_tac_toe {
namespace {

constexpr std::array<std::array<std::size_t, 3>, 8> winning_lines{{
    {{0, 1, 2}}, {{3, 4, 5}}, {{6, 7, 8}},
    {{0, 3, 6}}, {{1, 4, 7}}, {{2, 5, 8}},
    {{0, 4, 8}}, {{2, 4, 6}},
}};

}  // namespace

Game::Game() {
    reset();
}

void Game::play_move(std::size_t cell) {
    if (cell >= board_.size()) {
        throw InvalidMove("Choose a cell from 1 to 9");
    }
    if (is_over()) {
        throw InvalidMove("The game is already over");
    }
    if (board_[cell] != ' ') {
        throw InvalidMove("That cell is already occupied");
    }

    board_[cell] = current_player_;
    if (!is_over()) {
        current_player_ = current_player_ == 'X' ? 'O' : 'X';
    }
}

void Game::reset() noexcept {
    board_.fill(' ');
    current_player_ = 'X';
}

const std::array<char, 9>& Game::board() const noexcept {
    return board_;
}

char Game::current_player() const noexcept {
    return current_player_;
}

char Game::winner() const noexcept {
    for (const auto& line : winning_lines) {
        const char mark = board_[line[0]];
        if (mark != ' ' && mark == board_[line[1]] && mark == board_[line[2]]) {
            return mark;
        }
    }
    return ' ';
}

bool Game::is_draw() const noexcept {
    return winner() == ' ' &&
           std::find(board_.begin(), board_.end(), ' ') == board_.end();
}

bool Game::is_over() const noexcept {
    return winner() != ' ' || is_draw();
}

}  // namespace tic_tac_toe
