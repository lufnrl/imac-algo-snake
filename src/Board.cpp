#include "Board.hpp"

Board::Board(int board_width, int board_height)
    : width{board_width}, height{board_height}, walls(board_height, std::vector<bool>(board_width, false))
{
    for (int x{0}; x < width; ++x)
    {
        walls[0][x] = true;
        walls[height - 1][x] = true;
    }

    for (int y{0}; y < height; ++y)
    {
        walls[y][0] = true;
        walls[y][width - 1] = true;
    }
}

bool Board::is_wall(Position const& position) const
{
    if (position.x < 0 || position.x >= width || position.y < 0 || position.y >= height)
    {
        return true;
    }

    return walls[position.y][position.x];
}
