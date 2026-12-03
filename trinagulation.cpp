#include "arbitrary_p.hpp"
#include "orientation.hpp"
#include <algorithm>
#include <stack>

using Diagonal = std::pair<sf::Vector2f, sf::Vector2f>;



static void processSameChain(
    const sf::Vector2f& current,
    bool isLeftChain,
    std::stack<sf::Vector2f>& vertexStack,
    std::vector<Diagonal>& diagonals
)
{
    sf::Vector2f last = vertexStack.top();
    vertexStack.pop();

    while (!vertexStack.empty())
    {
        sf::Vector2f next = vertexStack.top();

        float turn = orientation(current, last, next);

        bool valid = isLeftChain
        ? turn < 0
        : turn > 0;

        if (!valid)
            break;

        diagonals.push_back({current, next});

        last = next;
        vertexStack.pop();
    }

    vertexStack.push(last);
    vertexStack.push(current);
}

static void processDifferentChains(
    const sf::Vector2f& current,
    const sf::Vector2f& previous,
    std::stack<sf::Vector2f>& vertexStack,
    std::vector<Diagonal>& diagonals
)
{
    while (!vertexStack.empty())
    {
        sf::Vector2f vertex = vertexStack.top();
        vertexStack.pop();

        // Skip the last popped vertex
        if (!vertexStack.empty())
        {
            diagonals.push_back({current, vertex});
        }
    }

    vertexStack.push(previous);
    vertexStack.push(current);
}

static bool containsVertex(
    const std::vector<sf::Vector2f>& chain,
    const sf::Vector2f& vertex
)
{
    for (const auto& p : chain)
    {
        if (p == vertex)
            return true;
    }

    return false;
}

static bool sameChain(
    const sf::Vector2f& a,
    const sf::Vector2f& b,
    const Chains& chains
)
{
    bool aLeft = containsVertex(chains.left, a);
    bool bLeft = containsVertex(chains.left, b);

    bool aRight = containsVertex(chains.right, a);
    bool bRight = containsVertex(chains.right, b);

    return (aLeft && bLeft) || (aRight && bRight);
}

std::stack<sf::Vector2f> initializeStack(
    const std::vector<sf::Vector2f>& polygon
)
{
    std::stack<sf::Vector2f> vertexStack;

    // Step 1: Sort vertices
    std::vector<sf::Vector2f> vertices = sortVertices(polygon);

    // Step 2: Push the first two vertices
    if (vertices.size() >= 2)
    {
        vertexStack.push(vertices[0]);
        vertexStack.push(vertices[1]);
    }

    return vertexStack;
}


std::vector<sf::Vector2f> sortVertices(
    const std::vector<sf::Vector2f>& points
)
{
    std::vector<sf::Vector2f> vertices = points;

    std::sort(vertices.begin(), vertices.end(),
        [](const sf::Vector2f& p, const sf::Vector2f& q)
        {
            if (p.y != q.y)
                return p.y > q.y;

            return p.x < q.x;
        });

    return vertices;
}

Chains splitChains(const std::vector<sf::Vector2f>& polygon)
{
    Chains chains;

    if (polygon.size() < 3)
        return chains;

    int top = 0;
    int bottom = 0;

    // Find top and bottom vertices
    for (int i = 1; i < polygon.size(); i++)
    {
        if (polygon[i].y < polygon[top].y ||
            (polygon[i].y == polygon[top].y &&
             polygon[i].x < polygon[top].x))
        {
            top = i;
        }

        if (polygon[i].y > polygon[bottom].y ||
            (polygon[i].y == polygon[bottom].y &&
             polygon[i].x > polygon[bottom].x))
        {
            bottom = i;
        }
    }

    int n = static_cast<int>(polygon.size());

    // First chain: forward through polygon
    std::vector<sf::Vector2f> forward;
    int i = top;

    while (i != bottom)
    {
        forward.push_back(polygon[i]);
        i = (i + 1) % n;
    }
    forward.push_back(polygon[bottom]);

    // Second chain: backward through polygon
    std::vector<sf::Vector2f> backward;
    i = top;

    while (i != bottom)
    {
        backward.push_back(polygon[i]);
        i = (i - 1 + n) % n;
    }
    backward.push_back(polygon[bottom]);

    // Determine which chain is left and which is right
    if (forward.size() > 1 && backward.size() > 1 &&
        forward[1].x < backward[1].x)
    {
        chains.left = forward;
        chains.right = backward;
    }
    else
    {
        chains.left = backward;
        chains.right = forward;
    }

    return chains;

    
}

std::vector<Diagonal> triangulate(
    const std::vector<sf::Vector2f>& polygon
)
{
    std::vector<Diagonal> diagonals;

    if (polygon.size() < 3)
        return diagonals;

    // Step 1: Sort vertices
    std::vector<sf::Vector2f> vertices = sortVertices(polygon);

    // Step 2: Split into chains
    Chains chains = splitChains(polygon);

    // Step 3: Initialize stack
    std::stack<sf::Vector2f> vertexStack = initializeStack(polygon);

    // Step 4: Process intermediate vertices
    for (size_t i = 2; i + 1 < vertices.size(); i++)
    {
        sf::Vector2f current = vertices[i];
        sf::Vector2f previous = vertices[i - 1];

        if (sameChain(current, vertexStack.top(), chains))
        {
            bool isLeftChain = containsVertex(chains.left, current);

            processSameChain(
                current,
                isLeftChain,
                vertexStack,
                diagonals
            );
        }
        else
        {
            processDifferentChains(
                current,
                previous,
                vertexStack,
                diagonals
            );
        }
    }

    // Step 5: Process last vertex
    sf::Vector2f last = vertices.back();

    vertexStack.pop();

    while (vertexStack.size() > 1)
    {
        diagonals.push_back({last, vertexStack.top()});
        vertexStack.pop();
    }

    return diagonals;
}
