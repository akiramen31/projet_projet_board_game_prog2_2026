#pragma once
#ifndef GAME_H
#define GAME_H

#include "Common.h"

#define KEY sf::Keyboard::isKeyPressed
#define KEY_CHOICE sf::Keyboard::Key


namespace Game
{
	enum InGameState
	{
		InBoard,
		InMarket,
		InSmith,
		InBattle,
		InMap,
		InInventory
	};

	class GameView
	{
	public:
		InGameState inGameState = InBoard;
		sf::View viewPlayer;
		sf::View viewUI;
		sf::View viewBoard;
		sf::View viewMarket;
		sf::View viewSmith;
		sf::View viewBattle;
		sf::View viewMap;
		sf::View viewInventory;

		sf::View CreateView(sf::FloatRect viewSize, sf::Vector2f centerPosition, sf::FloatRect viewPort);
	private:
	};


	void Load();
	void PollEvent(sf::RenderWindow& _window);
	void Update(sf::RenderWindow& _window, float _dt);
	void Draw(sf::RenderWindow& _window);
	void CleanUp();
}


#endif 