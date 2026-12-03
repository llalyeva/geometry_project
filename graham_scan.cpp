#include <algorithm>
#include <vector>
#include "graham_scan.hpp"
#include "orientation.hpp"

std::vector<sf::Vector2f> grahamScan(
    const std::vector<sf::Vector2f>& points
)
{
    if (points.size() < 3) {
        return {};
    }

    // pivot
    int pivot = 0;
    for (int i = 1; i < points.size(); i++) {

        if (points[i].y < points[pivot].y ||
            (points[i].y == points[pivot].y && points[i].x < points[pivot].x)) {
            pivot = i;
        }
    }

    // make a copy from static points array
    std::vector<sf::Vector2f> sorted = points;

    //put pivot in index 0 
    std::swap(sorted[pivot], sorted[0]);

    // sort
    sf::Vector2f pivotPoint = sorted[0];
    std::sort(sorted.begin() + 1, sorted.end(),
        [&pivotPoint](const sf::Vector2f& a, const sf::Vector2f& b) {
            float cross = (a.x - pivotPoint.x) * (b.y - pivotPoint.y)
                - (a.y - pivotPoint.y) * (b.x - pivotPoint.x);

            if (cross == 0) {
                float v1 = (a.x - pivotPoint.x) * (a.x - pivotPoint.x) + (a.y - pivotPoint.y) * (a.y - pivotPoint.y);
                float v2 = (b.x - pivotPoint.x) * (b.x - pivotPoint.x) + (b.y - pivotPoint.y) * (b.y - pivotPoint.y);
                return v1 < v2;
            }

            return cross > 0;
        });

    std::vector <int> s;
    s.push_back(0);
    s.push_back(1);

    for (int i = 2; i < sorted.size(); i++) {
        while (s.size() >= 2) {
            if (orientation(sorted[s[s.size() - 2]], sorted[s[s.size() - 1]], sorted[i]) <= 0) {
                s.pop_back();
            }
            else {
                break;
            }
        }
        s.push_back(i);
    }

    std::vector<sf::Vector2f> hull;
    for (int i = 0; i < s.size(); i++) {
        hull.push_back(sorted[s[i]]);
    }
    return hull;
}