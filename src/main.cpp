#include <SFML/Graphics.hpp>
#include <random>
#include "./include/doublePendulum.hpp"
#define WIDTH 900
#define HEIGHT 600
#define L1 150
#define L2 200

int main()
{
	std::random_device rd;
	std::mt19937 gen(rd());
	float min = 0.0;
	float max = 360.0f;
	std::uniform_real_distribution<float> dis(min, max);

	sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "Double Pendulum");
	sf::Clock clock;
	DoublePendulum pendulum(sf::Vector2f(WIDTH / 2, HEIGHT / 3), L1, L2, dis(gen), dis(gen));

	while (window.isOpen())
	{
		float dt = clock.restart().asSeconds();
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
			if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
			{
				if (keyPressed->code == sf::Keyboard::Key::Space)
				{
					pendulum = DoublePendulum(sf::Vector2f(WIDTH / 2, HEIGHT / 3), L1, L2, dis(gen), dis(gen));
				}
			}
		}

		pendulum.update(dt);
		window.clear();
		pendulum.draw(window);
		window.display();
	}
}
