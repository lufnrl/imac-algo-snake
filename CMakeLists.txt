cmake_minimum_required(VERSION 3.26)
project(Snake LANGUAGES CXX)

include(FetchContent)

FetchContent_Declare(
    terminal_ctrl
    GIT_REPOSITORY https://github.com/dsmtE/terminal_ctrl
    GIT_TAG a911d289c86f812f02de5e16b4d39992b1d117cd
)
FetchContent_MakeAvailable(terminal_ctrl)

add_executable(snake
    src/main.cpp
    src/Position.cpp
    src/Board.cpp
    src/Snake.cpp
    src/Food.cpp
)

target_compile_features(snake PRIVATE cxx_std_20)
target_include_directories(snake PRIVATE include)
target_link_libraries(snake PRIVATE terminal_ctrl)
