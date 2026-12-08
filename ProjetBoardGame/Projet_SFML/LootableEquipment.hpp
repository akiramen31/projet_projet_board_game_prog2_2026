#pragma once
#ifndef LOOTABLEEQUIPMENT_HPP
#define LOOTABLEEQUIPMENT_HPP

#include "EquipmentDataManager.hpp"

class LootableEquipmentManager
{
public:
	LootableEquipmentManager(EquipmentDataManager* _EquipmentDataManager); 
	~LootableEquipmentManager();
	DroppableEquipment LootRandomEquipment();
	void ReplaceEquipmentInLootTable(DroppableEquipment _equipementToReplace);
	static vector<DroppableEquipment> lootableEquipment;
private:
	//int* demiTurnNbr; // IR ALICE
};

#endif //LOOTABLEEQUIPMENT_HPP