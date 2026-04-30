#include <SFML/Graphics.hpp>
#include <vector>
#include "./include/doublePendulum.hpp"
#define WIDTH 900
#define HEIGHT 600
#define L1 150
#define L2 200

int main()
{
	sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "Double Pendulum");
	
	DoublePendulum pendulum(sf::Vector2f(WIDTH / 2, 0), L1, L2, 90.f, 45.f);

	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
		}

		window.clear();

		pendulum.draw(window);

		window.display();
	}
}
