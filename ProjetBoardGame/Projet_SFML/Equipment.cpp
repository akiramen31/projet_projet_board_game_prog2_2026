#include "Equipment.hpp"
#include <cstdlib>

// Entirely made by Kilian

//Function to create an equipment with the specified attributes, initializing its properties such as type, rarity, case size, damage, bonus health, block points, counter damage, and special abilities (sweeping edge and multi-shot).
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

//Dummy function in wait for Alice's function to generate random equipment, this function creates a random equipment item with attributes based on its type and rarity, allowing for diverse gameplay experiences.
Equipment Equipment::GenerateRandomEquipment()
{
	EquipmentType type = static_cast<EquipmentType>(rand() % EQUIPMENT_COUNT);
	EquipmentRarity rarity = static_cast<EquipmentRarity>(rand() % RARITY_COUNT);
	int damage = 0;
	int caseSize = 1;
	int hpGain = 0;
	int blockPoint = 0;
	int counterDamage = 0;
	bool sweepingEdge = false;
	bool multiShot = false;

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
		sweepingEdge = true;
		caseSize = (rand() % 3) + 1;
		switch (caseSize)
		{
		case 1:
			damage = 10;
			break;
		case 2:
			damage = 30;
			break;
		case 3:
			damage = 55;
			break;

		}
		break;

	case MULTISPELL:
		multiShot = true;
		caseSize = (rand() % 3) + 1;
		switch (caseSize)
		{
		case 1:
			damage = 45;
			break;
		case 2:
			damage = 90;
			break;
		case 3:
			damage = 120;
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
		caseSize = (rand() % 2) + 2;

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

	return Equipment(type, rarity, caseSize, damage, hpGain, blockPoint, counterDamage, sweepingEdge, multiShot);
}