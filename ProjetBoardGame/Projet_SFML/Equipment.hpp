#pragma once

#include "Common.h"

class Equipment
{
public:
	Equipment(EquipmentType _type, EquipmentRarity _rarity, int _caseSize, int _damage, int _hpGain, int _blockPoint, int _counterDamage, bool _sweepingEdge, bool _multiShot);
	~Equipment();

	EquipmentRarity GetRarity() { return rarity; };
	EquipmentType GetType() { return type; };
	
	int GetHP() { return hpGain; };
	int GetDamage() { return damage; };
	int GetBlockPoint() { return blockPoint; };
	int GetCaseSize() { return caseSize; };
	int GetCounterDamage() { return counterDamage; };

	void SetHPGain(int _hpGain) { hpGain = _hpGain; };
	void SetBlockPoint(int _blockPoint) { blockPoint = _blockPoint; };
	void SetCounterDamage(int _counterDamage) { counterDamage = _counterDamage; };
	void SetDamage(int _damagePoint) { damage = _damagePoint; };

	bool sweepingEdge = false;
	bool multiShot = false;

private:
	EquipmentRarity rarity;
	EquipmentType type;
	int caseSize = 1;

	int damage = 0;
	int hpGain = 0;
	int blockPoint = 0;
	int counterDamage = 0;

};



Equipment::Equipment(EquipmentType _type, EquipmentRarity _rarity, int _caseSize, int _damage, int _hpGain, int _blockPoint, int _counterDamage, bool _sweepingEdge, bool _multiShot)
{
	type = _type;
	rarity = _rarity;
	caseSize = _caseSize;
	damage = _damage;
	hpGain = _hpGain;
	blockPoint = _blockPoint;
	counterDamage = _counterDamage;

	sweepingEdge = _sweepingEdge;
	multiShot = _multiShot;
}

Equipment::~Equipment()
{
}