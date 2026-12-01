// ============================================================
//  Projet-Type SFML 3.1 / C++17
// ============================================================

#include <SFML/Graphics.hpp>
#include "Board.hpp"
#include <iostream>

sf::Color randomcolor();

int main()
{
	srand((unsigned)time(nullptr));

	sf::RenderWindow window(sf::VideoMode({ 1500, 1000 }), "SFML works!");
	Board board(window.getSize());


	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
		}

		window.clear();

		sf::RectangleShape rect(sf::Vector2f(60.f, 60.f));
		rect.setFillColor(sf::Color::Green);
		rect.setRotation(sf::degrees(45.f));
		board.draw(window, rect);

		window.display();
	}
}