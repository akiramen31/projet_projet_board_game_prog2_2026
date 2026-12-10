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
#include "EquippedInventory.hpp"
#include "Dice.hpp"

enum BuffEvent
{
	BonusCoin, //done
	BonusCoinDice, //done
	BonusBlessing, //done
	BonusEquipement,
	BonusRefillPotions, //done
	BonusAddPotion //done
};

enum DebuffEvent
{
	BonusLostDiceValue,
	BonusLostCoin, //done
	BonusBatle,
	BonusCurse, //done
	BonusEmptyPotions, //done
	BonusEquipementLock,
	BonusCellLock
};

enum BlessingEvent
{
	BlessingCoin, //done
	BlessingAddDice,
	BlessingUpgradeItem,
	BlessingAddActivationItem,
	BlessingAddLine
};

enum CurseEvent
{
	CurseLostPotion, //done
	CurseTwoCellDeactivate,
	CurseItemDeactivate,
	CurseDiceDeactivate
};

enum CornerEvent
{
	TheFountains,
	TheMarket,
	TheForge,
	TheStart
};

struct Event
{
	int probabilityWeight;
};

class EventCellManager
{
public:
	EventCellManager();
	void DrawCoinCell(Player& _player);
	void DrawEventCell(Player& _player, Dice& _dice, bool isBuff);
	void DrawBlessing(Player& _player, Dice& _dice);
private:
	std::map<int, Event> m_buffEvent;
	std::map<int, Event> m_debuffEvent;
	std::map<int, Event> m_blessingEvent;
	std::map<int, Event> m_curseEvent;
	//draw cards event
	void DrawBuffEvent(Player& _player, Dice& _dice);
	void DrawDebuffEvent(Player& _player, Dice& _dice);
	void DrawCurse(Player& _player, Dice& _dice);
	//effect from card
	void EventCoin(Player& _player, int amount = 0, bool isBuff = true);
	void EventPotion(Player& _player, bool isBuff = true, bool addPot = false);
	void EventDice(Player& _player, Dice& _dice, bool isBuff = true);

	bool travelFountain = false;
	bool travelMarket = false;
	bool travelForge = false;
	bool travelStart = false;

#pragma region CornerCase

	void CheckCornerCase(CornerEvent _event, Player& _player);
	void ForgeCase(Player& _player);
	void MarketCase(Player& _player);
	void FountainCase(Player& _player);
	void StartCase(Player& _player);

#pragma endregion

};

#endif