#pragma once

#include <vector>
#include <SFML/System/Vector2.hpp>
#include <stack>
#include <utility>

using Diagonal = std::pair<sf::Vector2f, sf::Vector2f>;

std::vector<Diagonal> triangulate(
    const std::vector<sf::Vector2f>& polygon
);

std::stack<sf::Vector2f> initializeStack(
    const std::vector<sf::Vector2f>& polygon
);





std::vector<sf::Vector2f> arbitrary_poly(
    const std::vector<sf::Vector2f>& points
);

std::vector<sf::Vector2f> sortVertices(
    const std::vector<sf::Vector2f>& points
);

struct Chains
{
    std::vector<sf::Vector2f> left;
    std::vector<sf::Vector2f> right;
};

Chains splitChains(const std::vector<sf::Vector2f>& polygon);
