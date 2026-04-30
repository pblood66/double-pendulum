#include "./include/doublePendulum.hpp"
#include <cmath>
#define LINE_WEIGHT 5.f
#define WEIGHT_RADIUS 10.f
#define PI 3.14159265

DoublePendulum::DoublePendulum(sf::Vector2f pivot, float l1, float l2, float theta1, float theta2) : pivotPos(pivot), l1(l1), l2(l2), theta1(theta1), theta2(theta2)
{
    buildShapes();
}

void DoublePendulum::update(float dt)
{
}

void DoublePendulum::draw(sf::RenderWindow &window) const
{
    for (const auto &shape : shapes)
    {
        window.draw(*shape);
    }
}

void DoublePendulum::buildShapes()
{
    sf::Vector2f middlePos = getEndPoint(pivotPos, l1, theta1);
    sf::Vector2f endPos = getEndPoint(middlePos, l2, theta2);

    shapes.push_back(buildArm(pivotPos, l1, theta1));
    shapes.push_back(buildArm(middlePos, l2, theta2));
    shapes.push_back(buildWeight(middlePos));
    shapes.push_back(buildWeight(endPos));
}

void DoublePendulum::updateShapes()
{
}

sf::Vector2f DoublePendulum::getEndPoint(sf::Vector2f pos, float length, float theta)
{
    float x = length * std::sin(toRadians(theta));
    float y = length * std::cos(toRadians(theta));

    return sf::Vector2f(pos.x + y, pos.y + x);
}

float DoublePendulum::toRadians(float degrees)
{
    return degrees * (PI / 180);
}

std::unique_ptr<sf::RectangleShape> DoublePendulum::buildArm(sf::Vector2f pos, float length, float angle) const
{
    auto arm = std::make_unique<sf::RectangleShape>(sf::Vector2f(length, LINE_WEIGHT));
    arm->setPosition(pos);
    arm->setRotation(sf::degrees(angle));
    arm->setOrigin(sf::Vector2f(0.f, LINE_WEIGHT / 2.f));

    return arm;
}

std::unique_ptr<sf::CircleShape> DoublePendulum::buildWeight(sf::Vector2f pos) const
{
    auto weight = std::make_unique<sf::CircleShape>(WEIGHT_RADIUS);
    weight->setOrigin(sf::Vector2f(WEIGHT_RADIUS, WEIGHT_RADIUS));
    weight->setPosition(pos);
    weight->setFillColor(sf::Color::Red);

    return weight;
}