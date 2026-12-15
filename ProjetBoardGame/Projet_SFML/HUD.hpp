#pragma once
#ifndef HUD_HPP
#define HUD_HPP

#include "Common.h"

class HUDManager
{
public:
	HUDManager(int* _playerHP, int* _playerDamage, int* _playerBlock, int* _playerCoins);
	~HUDManager();
	void Update();
	void Draw(sf::RenderWindow& _window);

	static sf::Vector2f basePosition;
	int* playerHP = nullptr;
	int* playerDamage = nullptr;
	int* playerBlock = nullptr;
	int* playerCoins = nullptr;

	sf::Texture hudTexture;
	sf::Sprite hudSprite;
	sf::Sprite lifebarSprite;

private:

};

#endif
