#include "gift_wrapping.hpp"
#include "orientation.hpp"

std::vector<sf::Vector2f> giftWrapping(
    const std::vector<sf::Vector2f>& points
)
{
    if (points.size() < 3) {
        return {};
    }

    std::vector<sf::Vector2f> hull;

    int leftmost = 0;
    for (int i = 1; i < points.size(); i++) {

        if (points[i].x < points[leftmost].x) {
            leftmost = i;
        }
    }

    hull.push_back(points[leftmost]);

    int curr = leftmost;
    while (true)
    {
        int j = (curr + 1) % points.size();

        for (int i = 0; i < points.size(); i++)
        {
            float a = orientation(points[curr], points[j], points[i]);
            if (a > 0)
            {
                j = i;
            }
        }

        if (j == leftmost)
        {
            break;
        }

        hull.push_back(points[j]);
        curr = j;
    }

    return hull;
}
