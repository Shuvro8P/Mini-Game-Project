#include "game.hpp"

#include <charconv>
#include <iostream>
#include <string>
#include <system_error>

namespace {

void display_board(const tic_tac_toe::Game& game) {
    const auto& board = game.board();
    std::cout << '\n';
    for (std::size_t row = 0; row < 3; ++row) {
        for (std::size_t column = 0; column < 3; ++column) {
            const auto cell = row * 3 + column;
            std::cout << ' ' << (board[cell] == ' ' ? static_cast<char>('1' + cell) : board[cell]);
            if (column < 2) {
                std::cout << " |";
            }
        }
        std::cout << '\n';
        if (row < 2) {
            std::cout << "---+---+---\n";
        }
    }
    std::cout << '\n';
}

bool parse_cell(const std::string& input, std::size_t& cell) {
    int number = 0;
    const char* begin = input.data();
    const char* end = begin + input.size();
    const auto result = std::from_chars(begin, end, number);
    if (result.ec != std::errc{} || result.ptr != end || number < 1 || number > 9) {
        return false;
    }
    cell = static_cast<std::size_t>(number - 1);
    return true;
}

bool play_again() {
    while (true) {
        std::cout << "Play again? (y/n): ";
        std::string answer;
        if (!std::getline(std::cin, answer)) {
            return false;
        }
        if (answer == "y" || answer == "Y") {
            return true;
        }
        if (answer == "n" || answer == "N") {
            return false;
        }
        std::cout << "Enter y or n.\n";
    }
}

}  // namespace

int main() {
    tic_tac_toe::Game game;
    std::cout << "Tic-Tac-Toe: enter a cell number to place your mark.\n";

    bool playing = true;
    while (playing) {
        display_board(game);
        std::cout << "Player " << game.current_player() << ", choose a cell (1-9): ";
        std::string input;
        if (!std::getline(std::cin, input)) {
            std::cout << "\nInput ended. Goodbye.\n";
            return 0;
        }

        std::size_t cell = 0;
        if (!parse_cell(input, cell)) {
            std::cout << "Enter a whole number from 1 to 9.\n";
            continue;
        }
        try {
            game.play_move(cell);
        } catch (const tic_tac_toe::InvalidMove& error) {
            std::cout << error.what() << '\n';
            continue;
        }

        if (game.winner() != ' ') {
            display_board(game);
            std::cout << "Player " << game.winner() << " wins!\n";
        } else if (game.is_draw()) {
            display_board(game);
            std::cout << "It's a draw!\n";
        }

        if (game.is_over()) {
            playing = play_again();
            if (playing) {
                game.reset();
            }
        }
    }
    std::cout << "Thanks for playing!\n";
    return 0;
}
