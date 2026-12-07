#pragma once

#include "Common.h"

// Entirely made by Kilian
class Equipment
{
public:
	Equipment(EquipmentType _type, EquipmentRarity _rarity, int _caseSize, int _damage, int _hpGain, int _blockPoint, int _counterDamage, bool _sweepingEdge, bool _multiShot);
	~Equipment();

	EquipmentRarity GetRarity() { return rarity; };
	EquipmentType GetType() { return type; };
	// Basic getters for the equipment's attributes, allowing for retrieval of its properties such as rarity, type, bonus health, damage, block points, case size, and counter damage.
	int GetBonusHP() { return bonusHP; };
	int GetDamage() { return damage; };
	int GetBlockPoint() { return blockPoint; };
	int GetCaseSize() { return caseSize; };
	int GetCounterDamage() { return counterDamage; };

	// Basic setters for the equipment's attributes, allowing for modification of its properties such as rarity, type, bonus health, damage, block points, case size, and counter damage.
	void SetHPGain(int _hpGain) { bonusHP = _hpGain; };
	void SetBlockPoint(int _blockPoint) { blockPoint = _blockPoint; };
	void SetCounterDamage(int _counterDamage) { counterDamage = _counterDamage; };
	void SetDamage(int _damagePoint) { damage = _damagePoint; };

	static Equipment GenerateRandomEquipment();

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




