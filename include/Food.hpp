#ifndef SNAKE_FOOD_HPP
#define SNAKE_FOOD_HPP

#include <optional>
#include <random>

#include "Position.hpp"

struct Board;
struct Snake;

std::optional<Position> spawn_food(Board const& board, Snake const& snake, std::mt19937& random_engine);

#endif
