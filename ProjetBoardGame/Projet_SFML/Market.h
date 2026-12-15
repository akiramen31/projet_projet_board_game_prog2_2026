#pragma once
#ifndef MARKET_H
#define MARKET_H

#include "Common.h"
#include "Equipment.hpp"
#include "LootableEquipment.hpp"

class MarketPlace
{
public:
	MarketPlace();
	~MarketPlace() {};

	void EnterMarket();
	void ExitMarket();

	void Update();
	void Draw(sf::RenderWindow& _window);

	void SetTimerMarketIsActive(float _value) { timerMarketIsActive = _value; };
	void IncrementeTimerMarketIsActive(float _dt) { timerMarketIsActive += _dt; };
	float GetTimerMarketIsActive() { return timerMarketIsActive; };

	//bool GetMarketIsActive() { return marketIsActive; };

private:
	sf::Texture textureBG;
	sf::Sprite spriteBG;

	//bool marketIsActive = false;
	float timerMarketIsActive = 0.0f;

	std::map <int, Equipment*> equipment;
};



#endif 