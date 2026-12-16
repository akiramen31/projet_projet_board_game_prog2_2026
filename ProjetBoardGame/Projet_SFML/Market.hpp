#pragma once
#ifndef MARKET_H
#define MARKET_H

#include "Common.h"
#include "Equipment.hpp"
#include "LootableEquipment.hpp"
#include "Inventory.hpp"
#include "Player.hpp"

class MarketPlace
{
public:
	MarketPlace();
	~MarketPlace() {};

	void EnterMarket(LootableEquipmentManager& _lootableEquipement);
	void ExitMarket(LootableEquipmentManager& _lootableEquipement);

	void Update(sf::RenderWindow& _window, InventoryManager* _inventory, Player& _player, float _dt);
	void Draw(sf::RenderWindow& _window);


	void SetMarketActivate(bool _state) { marketIsActive = _state; };
	void SetTimerMarketIsActive(float _value) { timerMarketIsActive = _value; };
	void IncrementeTimerMarketIsActive(float _dt) { timerMarketIsActive += _dt; };
	float GetTimerMarketIsActive() { return timerMarketIsActive; };

	bool GetMarketIsActive() { return marketIsActive; };

private:
	std::string EquipementDataToString(Equipment* _equipement);
	void SetTextureForEquipement(EquipmentName _name);

	sf::Texture textureBG;
	sf::Sprite spriteBG;

	sf::Texture textureEquipment;
	sf::Sprite spriteEquipement;

	sf::Font font;

	bool marketIsActive = false;
	float timerMarketIsActive = 0.0f;

	bool isMousePressed = false;

	std::map <int, Equipment*> m_equipment;
	
	sf::FloatRect cellEquipement[3];
};



#endif 