// ============================================================
//  Projet-Type SFML 3.1 / C++17
// ============================================================

#include <SFML/Graphics.hpp>
#include "Board.hpp"
#include <iostream>

int main()
{
	srand((unsigned)time(nullptr));

	sf::RenderWindow window(sf::VideoMode({ 200, 200 }), "SFML works!");
	sf::CircleShape shape(100.f);
	shape.setFillColor(sf::Color::Green);

	Board board;
	board.InitBoard();
	board.NewBoardRound();

	for (size_t i = 0; i < board.m_board.size(); i++)
	{
		std::cout << "Cell " << i << ": Type = ";
		switch (board.m_board[i].type)
		{
		case Market:
		std::cout << "Market" << std::endl;
			break;
		case Smith:
			std::cout << "Smith" << std::endl;
			break;
		case Enemy:
			std::cout << "Enemy" << std::endl;
			break;
		case Buff:
			std::cout << "Buff" << std::endl;
			break;
		case Debuff:
			std::cout << "Debuff" << std::endl;
			break;
		case MiniBoss:
			std::cout << "MiniBoss" << std::endl;
			break;
		case Fountain:
			std::cout << "Fountain" << std::endl;
			break;
		default:
			break;
		}
	}

	while (window.isOpen())
	{
		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();
		}

		window.clear();
		window.draw(shape);
		window.display();
	}
}