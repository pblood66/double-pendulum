#include <SFML/Graphics.hpp>
#include <vector>
#define WIDTH 900
#define HEIGHT 600


std::vector<std::unique_ptr<sf::Shape>> drawPendulum(sf::Vector2f start, float length, float theta) {
	std::vector<std::unique_ptr<sf::Shape>> pendulum;
	
	auto arm = std::make_unique<sf::RectangleShape>(sf::Vector2f(length, 5.f));	
	arm->setPosition(start);
	arm->setRotation(sf::degrees(theta));
	
	pendulum.push_back(std::move(arm));
	
	return pendulum;
}

int main()
{
	sf::RenderWindow window( sf::VideoMode( { WIDTH, HEIGHT } ), "Double Pendulum");
	std::vector<std::unique_ptr<sf::Shape>> pendulum = drawPendulum(sf::Vector2f(WIDTH / 2, 0), 100, 90);


	while ( window.isOpen() )
	{
		while ( const std::optional event = window.pollEvent() )
		{
			if ( event->is<sf::Event::Closed>() )
				window.close();
		}

		window.clear();

		for (const auto& shape : pendulum) {
			window.draw(*shape);
		}

		window.display();
	}
}
