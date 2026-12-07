cmake_minimum_required(VERSION 3.16)
project(mini_game_project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(tic_tac_toe src/game.cpp)
target_include_directories(tic_tac_toe PUBLIC include)
target_compile_options(tic_tac_toe PRIVATE -Wall -Wextra -Wpedantic)

add_executable(tic_tac_toe_game src/main.cpp)
target_link_libraries(tic_tac_toe_game PRIVATE tic_tac_toe)

enable_testing()
add_executable(game_tests tests/test_game.cpp)
target_link_libraries(game_tests PRIVATE tic_tac_toe)
add_test(NAME game_tests COMMAND game_tests)
