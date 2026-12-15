#pragma once
#ifndef HUD_HPP
#define HUD_HPP

#include "Common.h"

class HUDManager
{
public:
	HUDManager();
	~HUDManager();
	void Update(int _playerHP, int _playerMaxHP, int _playerDamage, int _playerBlock, int _playerCoins, sf::RenderWindow& _window);
	void Draw(sf::RenderWindow& _window);

	static sf::Vector2f basePosition;
	int playerMaxHP = 0;
	int playerHP = 0;
	int playerDamage = 0;
	int playerBlock = 0;
	int playerCoins = 0;

	sf::Texture hudTexture;
	sf::Sprite hudSprite;
	sf::Sprite lifebarSprite;

	sf::Font font;
	sf::Text damageText;
	sf::Text blockText;
	sf::Text coinsText;
	bool hpBarHover = false;

private:

};

#endif
