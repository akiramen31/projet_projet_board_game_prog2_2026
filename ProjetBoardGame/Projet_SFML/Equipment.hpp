#pragma once

#include "Common.h"

class Equipment
{
public:
	Equipment(EquipmentType _type, EquipmentRarity _rarity, int _caseSize, int _damage, int _hpGain, int _blockPoint, int _counterDamage, bool _sweepingEdge, bool _multiShot);
	~Equipment();

	EquipmentRarity GetRarity() { return rarity; };
	EquipmentType GetType() { return type; };

	int GetBonusHP() { return bonusHP; };
	int GetDamage() { return damage; };
	int GetBlockPoint() { return blockPoint; };
	int GetCaseSize() { return caseSize; };
	int GetCounterDamage() { return counterDamage; };

	void SetHPGain(int _hpGain) { bonusHP = _hpGain; };
	void SetBlockPoint(int _blockPoint) { blockPoint = _blockPoint; };
	void SetCounterDamage(int _counterDamage) { counterDamage = _counterDamage; };
	void SetDamage(int _damagePoint) { damage = _damagePoint; };

	Equipment GenerateRandomEquipment();

	bool sweepingEdge = false;
	bool multiShot = false;

private:
	EquipmentRarity rarity;
	EquipmentType type;
	int caseSize = 1;

	int damage = 0;
	int bonusHP = 0;
	int blockPoint = 0;
	int counterDamage = 0;

};



Equipment::Equipment(EquipmentType _type, EquipmentRarity _rarity, int _caseSize, int _damage, int _hpGain, int _blockPoint, int _counterDamage, bool _sweepingEdge, bool _multiShot)
{
	type = _type;
	rarity = _rarity;
	caseSize = _caseSize;
	damage = _damage;
	bonusHP = _hpGain;
	blockPoint = _blockPoint;
	counterDamage = _counterDamage;

	sweepingEdge = _sweepingEdge;
	multiShot = _multiShot;
}

Equipment::~Equipment()
{
}

Equipment Equipment::GenerateRandomEquipment()
{
	EquipmentType type = static_cast<EquipmentType>(rand() % EQUIPMENT_COUNT);
	EquipmentRarity rarity = static_cast<EquipmentRarity>(rand() % RARITY_COUNT);
	int damage = 0;
	int caseSize = 0;
	int hpGain = 0;
	int blockPoint = 0;
	int counterDamage = 0;
	bool sweepingEdge = 0;
	bool multiShot = 0;

	switch (type)
	{
	case SWORD:
		caseSize = (rand() % 3) + 1;
		switch (caseSize)
		{
		case 1:
			damage = 20;
			break;
		case 2:
			damage = 40;
			break;
		case 3:
			damage = 80;
			break;
		}
		break;

	case SCIMITIAR:
		caseSize = (rand() % 3) + 1;
		switch (caseSize)
		{
		case 1:
			damage = 10;
			blockPoint = 10;
			break;
		case 2:
			damage = 25;
			blockPoint = 15;
			break;
		case 3:
			damage = 50;
			blockPoint = 30;
			break;
		}
		break;

	case DAGGER:
		caseSize = (rand() % 2) + 1;
		switch (caseSize)
		{
		case 1:
			damage = 40;
			break;
		case 2:
			damage = 80;
			break;
		}
		break;

	case SPEAR:
		caseSize = (rand() % 2) + 3;
		switch (caseSize)
		{
		case 3:
			damage = 30;
			break;
		case 4:
			damage = 40;
			break;
		}
		break;

	case AXE:
		caseSize = (rand() % 3) + 1;
		switch (caseSize)
		{
		case 1:
			damage = 10;
			sweepingEdge = true;
			break;
		case 2:
			damage = 30;
			sweepingEdge = true;
			break;
		case 3:
			damage = 55;
			sweepingEdge = true;
			break;
		}
		break;

	case MULTISPELL:
		caseSize = (rand() % 3) + 1;
		switch (caseSize)
		{
		case 1:
			damage = 45;
			multiShot = true;
			break;
		case 2:
			damage = 90;
			multiShot = true;
			break;
		case 3:
			damage = 120;
			multiShot = true;
			break;
		}
		break;

	case MONOSPELL:
		caseSize = 1;
		damage = 120;
		break;

	case HELMET:
		caseSize = (rand() % 3) + 1;
		switch (caseSize)
		{
		case 1:
			blockPoint = 10;
			hpGain = 15;
			break;
		case 2:
			blockPoint = 10;
			hpGain = 30;
			break;
		case 3:
			blockPoint = 20;
			hpGain = 50;
			break;
		}
		break;
	case CHESTPLATE:
		caseSize = (rand() % 3) + 1;
		switch (caseSize)
		{
		case 1:
			blockPoint = 20;
			hpGain = 25;
			break;
		case 2:
			blockPoint = 20;
			hpGain = 45;
			break;
		case 3:
			blockPoint = 30;
			hpGain = 80;
			break;
		}
		break;
	case SHIELD:
		caseSize = (rand() % 3) + 1;
		switch (caseSize)
		{
		case 1:
			blockPoint = 15;
			break;
		case 2:
			blockPoint = 35;
			break;
		case 3:
			blockPoint = 75;
			break;
		}
		break;
	case SPIKE_SHIELD:
		caseSize = (rand() % 3) + 2;
		switch (caseSize)
		{
		case 2:
			blockPoint = 25;
			counterDamage = 10;
			break;
		case 3:
			blockPoint = 50;
			counterDamage = 30;
			break;
		}
		break;
	default:
		break;
	}
	return Equipment(type, rarity, caseSize, damage, hpGain, blockPoint, counterDamage, false, false);
}