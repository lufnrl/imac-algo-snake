#include "Food.hpp"

#include <algorithm>

#include "Board.hpp"
#include "Snake.hpp"

std::optional<Position> spawn_food(Board const& board, Snake const& snake, std::mt19937& random_engine)
{
    std::vector<Position> empty_positions;

    for (int y{1}; y < board.height - 1; ++y)
    {
        for (int x{1}; x < board.width - 1; ++x)
        {
            Position position{x, y};

            if (board.is_wall(position))
            {
                continue;
            }

            bool occupied{false};
            for (Position const& body_position : snake.body)
            {
                if (position == body_position)
                {
                    occupied = true;
                    break;
                }
            }

            if (!occupied)
            {
                empty_positions.push_back(position);
            }
        }
    }

    if (empty_positions.empty())
    {
        return std::nullopt;
    }

    std::shuffle(empty_positions.begin(), empty_positions.end(), random_engine);
    return empty_positions.front();
}
