#pragma once
#ifndef GAME_H
#define GAME_H

#include "Common.h"

#define KEY sf::Keyboard::isKeyPressed
#define KEY_CHOICE sf::Keyboard::Key

//sf::SoundBuffer buySoundBuffer("Assets/Sound and Music/Alice_coins_gather_medium.ogg");
//sf::SoundBuffer playerHitBuffer("Assets/Sound and Music/player_hit.ogg");
//
//sf::Sound buySound(buySoundBuffer);
//sf::Sound playerHitSound(playerHitBuffer);


namespace Game
{
	enum InGameState
	{
		IN_BOARD,
		IN_MARKET,
		IN_SMITH,
		IN_BATTLE,
		//IN_MAP,
	};

	class GameView
	{
	public:
		InGameState inGameState = IN_BOARD;
		sf::View viewPlayer;
		sf::View viewHUD;
		sf::View viewBoard;
		sf::View viewMarket;
		sf::View viewSmith;
		sf::View viewBattle;
		sf::View viewMap;
		sf::View viewInventory;
		sf::View viewPotion;

		sf::View CreateView(sf::FloatRect viewSize, sf::Vector2f centerPosition, sf::FloatRect viewPort);
	private:

	};


	void Load();
	void PollEvent(sf::RenderWindow& _window);
	void Update(sf::RenderWindow& _window, float _dt);
	void Draw(sf::RenderWindow& _window);
	void CleanUp();
	void LaunchCellEvent();

}


#endif