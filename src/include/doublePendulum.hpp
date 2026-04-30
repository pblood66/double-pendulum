#pragma once
#include <SFML/Graphics.hpp>

enum ShapeIndex {
    ARM1 = 0,
    ARM2 = 1,
    MIDDLE_WEIGHT = 2,
    END_WEIGHT = 3
};

class DoublePendulum
{
public:
    DoublePendulum(sf::Vector2f pivot, float l1, float l2, float theta1, float theta2);
    void update(float dt);
    void draw(sf::RenderWindow &window) const;

private:
    void buildShapes();
    void updateShapes();
    sf::Vector2f getEndPoint(sf::Vector2f pos, float length, float theta);
    static float toRadians(float degrees);
    std::unique_ptr<sf::RectangleShape> DoublePendulum::buildArm(sf::Vector2f pos, float lenght, float angle) const;
    std::unique_ptr<sf::CircleShape> DoublePendulum::buildWeight(sf::Vector2f pos) const;
    float DoublePendulum::calcAccel1();
    float DoublePendulum::calcAccel2();

    sf::Vector2f pivotPos;
    float l1, l2;
    float theta1, theta2;
    std::vector<std::unique_ptr<sf::Shape>> shapes;

    float vel1 = 0.f, vel2 = 0.f;
    float acc1 = 0.f, acc2 = 0.f;
    float m1 = 5, m2 = 5;
};