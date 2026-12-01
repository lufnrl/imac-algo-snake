#ifndef SNAKE_BOARD_HPP
#define SNAKE_BOARD_HPP

#include <vector>

#include "Position.hpp"

struct Board
{
    int width;
    int height;
    std::vector<std::vector<bool>> walls;

    Board(int board_width, int board_height);

    bool is_wall(Position const& position) const;
};

#endif
