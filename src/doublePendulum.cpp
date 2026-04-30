#include "./include/doublePendulum.hpp"
#include <cmath>

constexpr float LINE_WEIGHT = 5.f;
constexpr float WEIGHT_RADIUS = 10.f;
constexpr float PI = 3.14159265;
constexpr float G = 1000;

DoublePendulum::DoublePendulum(sf::Vector2f pivot, float l1, float l2, float theta1, float theta2) : pivotPos(pivot), l1(l1), l2(l2), theta1(toRadians(theta1)), theta2(toRadians(theta2))
{
    buildShapes();
}

void DoublePendulum::update(float dt)
{
    acc1 = calcAccel1();
    acc2 = calcAccel2();
    theta1 += vel1 * dt;
    theta2 += vel2 * dt;
    vel1 += acc1 * dt;
    vel2 += acc2 * dt;

    updateShapes();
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
    sf::Vector2f middlePos = getEndPoint(pivotPos, l1, theta1);
    sf::Vector2f endPos = getEndPoint(middlePos, l2, theta2);

    shapes[ARM1]->setPosition(pivotPos);
    shapes[ARM1]->setRotation(sf::radians(-theta1 - (3 * PI / 2)));

    shapes[ARM2]->setPosition(middlePos);
    shapes[ARM2]->setRotation(sf::radians(-theta2 - (3 * PI / 2)));

    shapes[MIDDLE_WEIGHT]->setPosition(middlePos);
    shapes[END_WEIGHT]->setPosition(endPos);
}

sf::Vector2f DoublePendulum::getEndPoint(sf::Vector2f pos, float length, float theta)
{
    float x = length * std::sin(theta);
    float y = length * std::cos(theta);

    return sf::Vector2f(pos.x + x, pos.y + y);
}

float DoublePendulum::toRadians(float degrees)
{
    return degrees * (PI / 180);
}

std::unique_ptr<sf::RectangleShape> DoublePendulum::buildArm(sf::Vector2f pos, float length, float angle) const
{
    auto arm = std::make_unique<sf::RectangleShape>(sf::Vector2f(length, LINE_WEIGHT));
    arm->setRotation(sf::radians(angle));
    arm->setOrigin(sf::Vector2f(LINE_WEIGHT / 2.f, 0.f)); // origin first
    arm->setPosition(pos);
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

float DoublePendulum::calcAccel1()
{
    float num = -G * (2 * m1 + m2) * std::sin(theta1) - m2 * G * std::sin(theta1 - 2 * theta2) - 2 * std::sin(theta1 - theta2) * m2 * (vel2 * vel2 * l2 + vel1 * vel1 * l1 * std::cos(theta1 - theta2));
    float den = l1 * (2 * m1 + m2 - m2 * std::cos(2 * theta1 - 2 * theta2));
    return num / den;
}

float DoublePendulum::calcAccel2()
{
    float num = 2 * std::sin(theta1 - theta2) * (vel1 * vel1 * l1 * (m1 + m2) + G * (m1 + m2) * std::cos(theta1) + vel2 * vel2 * l2 * m2 * std::cos(theta1 - theta2));
    float den = l2 * (2 * m1 + m2 - m2 * std::cos(2 * theta1 - 2 * theta2));
    return num / den;
}
