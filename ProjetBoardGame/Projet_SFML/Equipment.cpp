// Biggest part made by : Alice
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//

#include "Equipment.hpp"
#include "LootableEquipment.hpp"

EquipmentDataManager* Equipment::equipmentDataManager = nullptr;
LootableEquipmentManager* Equipment::lootableEquipmentManager = nullptr;


// Modified by Alice + surcharge too so we can call it with a DroppableEquipment type or hand made 
// !!!Atention if you make it by hand you need to delete the coresponding equipment in lootableEquipment vector
Equipment::Equipment(EquipmentName _name, int _caseSize, EquipmentRarity _rarity)
{
	name = _name;
	rarity = _rarity;
	caseSize = _caseSize;

	// CHANGE THIS WITH GET INFO IN A CASE WITH THE _NAME AND SIZE + RARITY

	switch (_name)
	{
	case SWORD:
	case SCIMITAR:
	case DAGGER:
	case SPEAR:
	case AXE:
	case MULTISPELL:
	case MONOSPELL:
		mainDamage = equipmentDataManager->GetEquipmentInfo(_name,_caseSize,_rarity,WEAPON_FIRST_TARGET_DAMAGE);
		secondDamage = equipmentDataManager->GetEquipmentInfo(_name, _caseSize, _rarity,WEAPON_SPLIT_DAMAGE);
		blockPoint = equipmentDataManager->GetEquipmentInfo(_name, _caseSize, _rarity,WEAPON_REDUCTION_DAMAGE);
		bonusHP = 0;
		counterDamage = 0;
		break;
	case HELMET:
	case CHESTPLATE:
	case SHIELD:
	case SPIKE_SHIELD:
		blockPoint = equipmentDataManager->GetEquipmentInfo(_name, _caseSize, _rarity,ARMOR_REDUCTION_DAMAGE);
		counterDamage = equipmentDataManager->GetEquipmentInfo(_name, _caseSize, _rarity, ARMOR_COUNTER_DAMAGE);
		bonusHP = equipmentDataManager->GetEquipmentInfo(_name, _caseSize, _rarity, ARMOR_HP_GAIN);
		mainDamage = 0;
		secondDamage = 0;
		break;
	default:
		break;
	}
}

Equipment::Equipment(DroppableEquipment _droppableEquipment)
{
	name = _droppableEquipment.equipmentName;
	rarity = _droppableEquipment.equipmentRarity;
	caseSize = _droppableEquipment.size;

	// CHANGE THIS WITH GET INFO IN A CASE WITH THE _NAME AND SIZE + RARITY

	switch (_droppableEquipment.equipmentName)
	{
	case SWORD:
	case SCIMITAR:
	case DAGGER:
	case SPEAR:
	case AXE:
	case MULTISPELL:
	case MONOSPELL:
		mainDamage = equipmentDataManager->GetEquipmentInfo(_droppableEquipment, WEAPON_FIRST_TARGET_DAMAGE);
		secondDamage = equipmentDataManager->GetEquipmentInfo(_droppableEquipment, WEAPON_SPLIT_DAMAGE);
		blockPoint = equipmentDataManager->GetEquipmentInfo(_droppableEquipment, WEAPON_REDUCTION_DAMAGE);
		bonusHP = 0;
		counterDamage = 0;
		break;
	case HELMET:
	case CHESTPLATE:
	case SHIELD:
	case SPIKE_SHIELD:
		blockPoint = equipmentDataManager->GetEquipmentInfo(_droppableEquipment, ARMOR_REDUCTION_DAMAGE);
		counterDamage = equipmentDataManager->GetEquipmentInfo(_droppableEquipment, ARMOR_COUNTER_DAMAGE);
		bonusHP = equipmentDataManager->GetEquipmentInfo(_droppableEquipment, ARMOR_HP_GAIN);
		mainDamage = 0;
		secondDamage = 0;
		break;
	default:
		break;
	}
}

void Equipment::LoadEquipmentLink(EquipmentDataManager* _equipmentDataManager, LootableEquipmentManager* _lootableEquipmentManager)
{
	Equipment::equipmentDataManager = _equipmentDataManager;
	Equipment::lootableEquipmentManager = _lootableEquipmentManager;
}

Equipment::~Equipment() {}