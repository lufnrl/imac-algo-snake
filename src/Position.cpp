#include "Position.hpp"

bool operator==(Position const& first, Position const& second)
{
    return first.x == second.x && first.y == second.y;
}
