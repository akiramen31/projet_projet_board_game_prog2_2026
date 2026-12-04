#pragma once
#include "Common.h"
#include "Player.hpp"

enum BuffEvent
{
	BonusCoin,
	BonusCoinDice,
	BonusBlessing,
	BonusEquipement,
	BonusRefillPotions,
	BonusAddPotion
};

enum DebuffEvent
{
	BonusLostValue,
	BonusLostCoin,
	BonusBatle,
	BonusCurse,
	BonusEmptyPotions,
	BonusEquipementLock,
	BonusCellLock
};

enum BlessingEvent
{
	BlessingCoin,
	BlessingAddDice,
	BlessingUpgradeItem,
	BlessingAddActivationItem,
	BlessingAddLine
};

enum CurseEvent
{
	CurseLostPotion,
	CurseTwoCellDeactivate,
	CurseItemDeactivate,
	CurseDiceDeactivate
};

struct Event
{
	int probabilityWeight;
};

class EventCellManager
{
public:
	EventCellManager();
	void DrawBuffEvent(Player& _player);
	void DrawDebuffEvent(Player& _player);
	void DrawBlessing(Player& _player);
	void DrawCurse(Player& _player);
	void DrawCoinCell(Player& _player);
private:
	std::map<int, Event> m_buffEvent;
	std::map<int, Event> m_debuffEvent;
	std::map<int, Event> m_blessingEvent;
	std::map<int, Event> m_curseEvent;
	void EventCoin(Player& _player, int amount = 0, bool isBuff = true);
	void EventPotion(Player& _player, bool isBuff = true, bool addPot =false);
};