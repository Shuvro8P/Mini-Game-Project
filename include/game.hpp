#pragma once

#include <array>
#include <cstddef>
#include <stdexcept>

namespace tic_tac_toe {

class InvalidMove : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class Game {
public:
    Game();

    void play_move(std::size_t cell);
    void reset() noexcept;

    const std::array<char, 9>& board() const noexcept;
    char current_player() const noexcept;
    char winner() const noexcept;
    bool is_draw() const noexcept;
    bool is_over() const noexcept;

private:
    std::array<char, 9> board_;
    char current_player_;
};

}  // namespace tic_tac_toe
