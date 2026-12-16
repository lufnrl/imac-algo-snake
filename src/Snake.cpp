#include "Snake.hpp"

Snake::Snake(Position start, int initial_size)
    : direction{Direction::Right}, score{0}
{
    for (int i{0}; i < initial_size; ++i)
    {
        body.push_back(Position{start.x - i, start.y});
    }
}

Position Snake::get_next_head() const
{
    Position next{body.front()};

    if (direction == Direction::Up)
    {
        --next.y;
    }
    else if (direction == Direction::Down)
    {
        ++next.y;
    }
    else if (direction == Direction::Left)
    {
        --next.x;
    }
    else
    {
        ++next.x;
    }

    return next;
}

void Snake::move(bool grow)
{
    move_to(get_next_head(), grow);
}

void Snake::move_to(Position next, bool grow)
{
    body.insert(body.begin(), next);

    if (!grow)
    {
        body.pop_back();
    }
}

void Snake::change_direction(Direction new_direction)
{
    if (direction == Direction::Up && new_direction == Direction::Down)
    {
        return;
    }
    if (direction == Direction::Down && new_direction == Direction::Up)
    {
        return;
    }
    if (direction == Direction::Left && new_direction == Direction::Right)
    {
        return;
    }
    if (direction == Direction::Right && new_direction == Direction::Left)
    {
        return;
    }

    direction = new_direction;
}

bool Snake::hits_self() const
{
    Position const& head{body.front()};

    for (std::size_t i{1}; i < body.size(); ++i)
    {
        if (head == body[i])
        {
            return true;
        }
    }

    return false;
}
