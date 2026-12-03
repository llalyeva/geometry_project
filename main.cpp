#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <stdio.h>
#include <iostream>
#include <string>
#include <vector>
#include "gift_wrapping.hpp"
#include "graham_scan.hpp"
#include "arbitrary_p.hpp"


enum class Mode { Add, Move };

int main()
{
    srand(time(nullptr));

    sf::RenderWindow window(
        sf::VideoMode({ 800, 600 }),
        "Basic Framework"
    );

    std::vector<sf::CircleShape> points;
    std::vector<sf::Vector2f> currentHull;

    std::vector<Diagonal> currentDiagonals;

    Mode currentMode = Mode::Add;
    int selectedPoint = -1;
    bool dragging = false;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::R) {
                    currentHull.clear();
                    for (int i = 0; i < 60; i++)
                    {
                        float x = 50 + (rand() % 700);
                        float y = 50 + (rand() % 500);
                        sf::CircleShape point(5.f);
                        point.setPosition({ x, y });
                        points.push_back(point);
                    }
                }
                if (keyPressed->code == sf::Keyboard::Key::A)
                {
                    currentMode = Mode::Add;
                    std::cout << "Mode: ADD\n";
                }
                if (keyPressed->code == sf::Keyboard::Key::M)
                {
                    currentMode = Mode::Move;
                    dragging = false;
                    std::cout << "Mode: MOVE\n";
                }
                if (keyPressed->code == sf::Keyboard::Key::C)
                {
                    currentHull.clear();
                    points.clear();
                    currentDiagonals.clear();
                }
                if (keyPressed->code == sf::Keyboard::Key::G)
                {
                    std::vector<sf::Vector2f> positions;
                    for (const auto& point : points)
                    {
                        positions.push_back(point.getPosition());
                    }
                    currentDiagonals.clear();
                    currentHull = giftWrapping(positions);
                    currentDiagonals.clear();
                }
                if (keyPressed->code == sf::Keyboard::Key::Q)
                {
                    std::vector<sf::Vector2f> positions;
                    for (const auto& point : points)
                    {
                        positions.push_back(point.getPosition());
                    }
                    currentDiagonals.clear();
                    currentHull = grahamScan(positions);
                }

                if (keyPressed->code == sf::Keyboard::Key::T)
                {
                    std::vector<sf::Vector2f> positions;

                    for (const auto& point : points)
                    {
                        positions.push_back(point.getPosition());
                    }

                    currentHull = arbitrary_poly(positions);

                    Chains chains = splitChains(positions);

                    std::cout << "Left: " << chains.left.size() << "\n";
                    std::cout << "Right: " << chains.right.size() << "\n";

                    auto vertexStack = initializeStack(positions);

                    std::cout << "Stack size: " << vertexStack.size() << "\n";

                    if (!vertexStack.empty())
                    {
                        sf::Vector2f top = vertexStack.top();

                        std::cout << "Top vertex: "
                                << top.x << ", " << top.y << "\n";
                    }

                    currentDiagonals = triangulate(positions);

                    for (const auto& diagonal : currentDiagonals)
                    {
                        std::cout << "("
                                << diagonal.first.x << ", "
                                << diagonal.first.y << ") -> ("
                                << diagonal.second.x << ", "
                                << diagonal.second.y << ")\n";
                    }}
            }

            if (const auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
            {
                float mouseX = static_cast<float>(mousePressed->position.x);
                float mouseY = static_cast<float>(mousePressed->position.y);

                if (mousePressed->button == sf::Mouse::Button::Left)
                {
                    if (currentMode == Mode::Add)
                    {
                        sf::CircleShape point(5.f);
                        point.setPosition({ mouseX, mouseY });
                        points.push_back(point);
                    }
                    else if (currentMode == Mode::Move)
                    {
                        for (int i = 0; i < points.size(); i++)
                        {
                            float x = points[i].getPosition().x;
                            float y = points[i].getPosition().y;

                            if (mouseX >= x && mouseX <= x + 10 &&
                                mouseY >= y && mouseY <= y + 10)
                            {
                                selectedPoint = i;
                                dragging = true;
                                break;
                            }
                        }
                    }
                }
                else if (mousePressed->button == sf::Mouse::Button::Right)
                {
                    for (int i = 0; i < points.size(); i++)
                    {
                        float pointX = points[i].getPosition().x;
                        float pointY = points[i].getPosition().y;

                        if (mouseX >= pointX && mouseX <= pointX + 10 &&
                            mouseY >= pointY && mouseY <= pointY + 10)
                        {
                            points.erase(points.begin() + i);
                            break;
                        }
                    }
                }
            }

            if (const auto* mouseMoved = event->getIf<sf::Event::MouseMoved>())
            {
                if (dragging && selectedPoint != -1)
                {
                    points[selectedPoint].setPosition({
                        static_cast<float>(mouseMoved->position.x),
                        static_cast<float>(mouseMoved->position.y)
                        });
                }
            }

            if (const auto* mouseReleased = event->getIf<sf::Event::MouseButtonReleased>())
            {
                if (mouseReleased->button == sf::Mouse::Button::Left)
                {
                    dragging = false;
                    selectedPoint = -1;
                }
            }
        }

        window.clear();

        for (const auto& point : points)
        {
            window.draw(point);
        }

        if (currentHull.size() >= 2)
        {
            sf::VertexArray hullLines(sf::PrimitiveType::LineStrip, currentHull.size() + 1);
            
            for (size_t i = 0; i < currentHull.size(); ++i)
            {
                hullLines[i].position = sf::Vector2f(currentHull[i].x + 5.f, currentHull[i].y + 5.f);
                hullLines[i].color = sf::Color::Green; 
            }
            
            hullLines[currentHull.size()].position = sf::Vector2f(currentHull[0].x + 5.f, currentHull[0].y + 5.f);
            hullLines[currentHull.size()].color = sf::Color::Green;

            window.draw(hullLines);
        }


      for (const auto& diagonal : currentDiagonals)
            {
                sf::Vertex line[2];

                line[0].position = diagonal.first + sf::Vector2f(5.f, 5.f);
                line[0].color = sf::Color::Red;

                line[1].position = diagonal.second + sf::Vector2f(5.f, 5.f);
                line[1].color = sf::Color::Red;

                window.draw(line, 2, sf::PrimitiveType::Lines);
            }
        
        window.display();
    }

    return 0;
}