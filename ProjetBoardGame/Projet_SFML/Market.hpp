
#pragma once
#ifndef MARKET_H
#define MARKET_H

#include "Common.h"
#include "Equipment.hpp"
#include "LootableEquipment.hpp"
#include "Inventory.hpp"
#include "Player.hpp"
#include "CombatScene.hpp"
#include "EventCell.hpp"

class MarketPlace
{
public:
	MarketPlace();
	~MarketPlace() {};

	void EnterMarket(LootableEquipmentManager& _lootableEquipement, InventoryManager* _inventory, Player& _player);
	void ExitMarket(LootableEquipmentManager& _lootableEquipement, Player& _player, CombatScene& _combatScene);

	void Update(sf::RenderWindow& _window, LootableEquipmentManager& _lootableEquipement, InventoryManager* _inventory, Player& _player, float _dt);
	void Draw(sf::RenderWindow& _window);


	void SetMarketActivate(bool _state) { marketIsActive = _state; };
	void SetTimerMarketIsActive(float _value) { timerMarketIsActive = _value; };
	void IncrementeTimerMarketIsActive(float _dt) { timerMarketIsActive += _dt; };
	float GetTimerMarketIsActive() { return timerMarketIsActive; };

	bool GetMarketIsActive() { return marketIsActive; };

private:
	std::string EquipementDataToString(Equipment* _equipement);
	void SetTextureForEquipement(EquipmentName _name);
	bool IsPlayerAbleToBuyRow(InventoryManager* _inventory, Player& _player);

	sf::Texture textureBG;
	sf::Sprite spriteBG;

	sf::Texture textureEquipments;
	sf::Sprite spriteEquipement;

	sf::Font font;
	sf::Text text;

	bool marketIsActive = false;
	float timerMarketIsActive = 0.0f;

	bool isMousePressed = false;

	std::map <int, Equipment*> m_equipment;
	
	sf::FloatRect rectSell;

	sf::FloatRect rectEquipement[3];
	bool isEquipmentInCell[3];
	string textEquipment[3];

	sf::FloatRect rectBlessing;
	bool isBlessingBought = false;
	int costBlessing = 0;
	string textBlessing;
	BlessingEvent blessing;
};



#endif 