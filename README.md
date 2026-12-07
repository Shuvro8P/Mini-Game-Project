# Mini Game Project: Tic-Tac-Toe

A two-player console Tic-Tac-Toe game in C++17, with a reusable game-logic class and no third-party dependencies.

## Features

- 3x3 board displayed after each valid move
- Alternating X/O turns with invalid and occupied-cell checks
- Detection of all horizontal, vertical, and diagonal wins, plus draws
- Replay prompt after each finished game
- Unit tests covering turn handling, win lines, draw, reset, and invalid moves

## Build and run

Requirements: a C++17 compiler and CMake 3.16 or newer.

```bash
cmake -S . -B build
cmake --build build
./build/tic_tac_toe_game
```

Enter numbers 1 through 9 to choose a board cell. The board shows the current cell numbers.

## Run tests

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
