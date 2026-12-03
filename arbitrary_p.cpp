#include "arbitrary_p.hpp"

std::vector<sf::Vector2f> arbitrary_poly(
    const std::vector<sf::Vector2f>& points
)
{
    if (points.size() < 3)
        return {};

    return points;
}