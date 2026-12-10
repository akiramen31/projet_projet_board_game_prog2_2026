// Made by : Alice and Kilian
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//

#pragma once
#ifndef EQUIPMENT_HPP
#define EQUIPMENT_HPP
#include "LootableEquipment.hpp"

// Worked by Kilian and Alice (for the random generate weapon and agregation)
class Equipment
{
public:
	Equipment(EquipmentName _name, int _caseSize, EquipmentRarity _rarity);
	Equipment(DroppableEquipment _droppableEquipment);
	~Equipment();
	static void LoadEquipmentLink(EquipmentDataManager* _equipmentDataManager, LootableEquipmentManager* _lootableEquipmentManager);


	void GetNextRarity();
	void GetRarityValues();
	void GetNewPriceFromRarity();
	void GetRarityValues(EquipmentRarity _rarity);
	// Basic getters for the equipment's attributes, allowing for retrieval of its properties such as rarity, type, bonus health, damage, block points, case size, and counter damage.
	
	EquipmentName GetName() { return name; };
	int GetCaseSize() { return caseSize; };
	EquipmentRarity GetRarity() { return rarity; };
	int GetBonusHP() { return bonusHP; };
	int GetMainDamage() { return mainDamage; };
	int GetSecondDamage() { return secondDamage; };
	int GetBlockPoint() { return blockPoint; };
	int GetCounterDamage() { return counterDamage; };

	// Basic setters for the equipment's attributes, allowing for modification of its properties such as rarity, type, bonus health, damage, block points, case size, and counter damage.
	void SetArmorStats(int _reductionDamage, int _counterDamage, int _hpGain) { blockPoint = _reductionDamage; counterDamage = _counterDamage; bonusHP = _hpGain; };
	void SetWeaponStats(int _mainDamagePoint, int _secondDamagepoint, int _reducedDamage) { mainDamage = _mainDamagePoint; secondDamage = _secondDamagepoint; blockPoint = _reducedDamage; };

	vector<DroppableEquipment> droppableEquipment;

	static EquipmentDataManager* equipmentDataManager;
	static LootableEquipmentManager* lootableEquipmentManager;


private:
	EquipmentRarity rarity;
	EquipmentName name;
	int caseSize = 1;

	int mainDamage = 0;
	int secondDamage = 0;
	int blockPoint = 0;
	int bonusHP = 0;
	int counterDamage = 0;
	int worthValue = 0;
};

#endif