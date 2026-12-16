// Biggest part made by : Akira
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//

#pragma once
#ifndef EVENTCELL_HPP
#define EVENTCELL_HPP
#include "Common.h"
#include "Player.hpp"
#include "Equipment.hpp"
#include "Inventory.hpp"
#include "Dice.hpp"
#include "LootableEquipment.hpp"
#include "CombatScene.hpp"
#include "Enemy.hpp"

#pragma region Akira
enum BuffEvent
{
	BONUS_COIN, //done
	BONUS_COIN_RAND, //done
	BONUS_BLESSING, //done
	BONUS_EQUIPEMENT, //done
	BONUS_REFILL_POTIONS, //done
	BONUS_ADD_POTION //done
};

enum DebuffEvent
{
	BONUS_LOST_VALUE, //done
	BONUS_LOST_COIN, //done
	BONUS_BATTLE, //done
	BONUS_CURSE, //done
	BONUS_EMPTY_POTIONS, //done
};

enum BlessingEvent
{
	BLESSING_COIN, //done
	BLESSING_ADD_DICE, //done
	BLESSING_UPGRADE_ITEM, //done
	//BLESSING_ADD_ACTIVATION_ITEM,
	//BLESSING_ADD_LINE
};

enum CurseEvent
{
	CURSE_LOST_POTION, //done
	//CURSE_TWO_CELL_DEACTIVATED,
	//CURSE_EQUIPEMENT_DEACTIVATED,
	//CURSE_DICE_DEACTIVATED
};

enum CornerEvent
{
	FOUNTAIN_CELL,
	MARKET_CELL,
	FORGE_CELL,
	START_CELL
};

struct Event
{
	int probabilityWeight;
};

class EventCellManager
{
public:
	EventCellManager();

	void updateEventCellManager(float _dt);
	void DrawEventCellManager(sf::RenderWindow& _window);

	void DrawCoinCell(Player& _player);
	bool DrawEventCell(Player& _player, Dice& _dice, InventoryManager& _inventory, LootableEquipmentManager& _lootableEquipement, bool isBuff = true);
	void DrawBlessing(Player& _player, Dice& _dice, InventoryManager& _inventory);
private:
	std::map<int, Event> m_buffEvent;
	std::map<int, Event> m_debuffEvent;
	std::map<int, Event> m_blessingEvent;
	std::map<int, Event> m_curseEvent;
	//draw cards event
	void DrawBuffEvent(Player& _player, Dice& _dice, InventoryManager& _inventory, LootableEquipmentManager& _lootableEquipement);
	bool DrawDebuffEvent(Player& _player, Dice& _dice, InventoryManager& _inventory);
	void DrawCurse(Player& _player, Dice& _dice, InventoryManager& _inventory);
	//effect from card
	void EventCoin(Player& _player, int amount = 0, bool isBuff = true);
	void EventPotion(Player& _player, bool isBuff = true, bool addPot = false);
	void EventDice(Player& _player, Dice& _dice, bool isBuff = true);

	bool travelFountain = false;
	bool travelMarket = false;
	bool travelForge = false;
	bool travelStart = false;

	void SetTextEvent(string _string);

	int GetWeightedRandomIndex(const std::map<int, Event>& eventMap);

	sf::Font font;
	sf::Text text;
	float timerText = 0;

#pragma region CornerCase

	void CheckCornerCase(CornerEvent _event, Player& _player);
	void ForgeCase(Player& _player);
	void MarketCase(Player& _player);
	void FountainCase(Player& _player);
	void StartCase(Player& _player);

#pragma endregion

};

#pragma endregion
#endif