#include "orientation.hpp"

float orientation(sf::Vector2f p1, sf::Vector2f p2, sf::Vector2f p3)
{
    float a = p2.x - p1.x;
    float b = p2.y - p1.y;
    float c = p3.x - p1.x;
    float d = p3.y - p1.y;

    float res = (a * d) - (b * c);

    return res;
}