#ifndef SNAKE_POSITION_HPP
#define SNAKE_POSITION_HPP

struct Position
{
    int x;
    int y;
};

bool operator==(Position const& first, Position const& second);

#endif