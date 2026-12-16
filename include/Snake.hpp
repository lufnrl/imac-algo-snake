#ifndef SNAKE_SNAKE_HPP
#define SNAKE_SNAKE_HPP

#include <vector>

#include "Position.hpp"

enum class Direction
{
    Up,
    Down,
    Left,
    Right
};

struct Snake
{
    std::vector<Position> body;
    Direction direction;
    int score;

    Snake(Position start, int initial_size);

    Position get_next_head() const;
    void move(bool grow = false);
    void move_to(Position next, bool grow = false);
    void change_direction(Direction new_direction);
    bool hits_self() const;
};

#endif
