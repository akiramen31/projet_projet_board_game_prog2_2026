// Biggest part made by : Alice
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//

#pragma once
#ifndef LOOTABLEEQUIPMENT_HPP
#define LOOTABLEEQUIPMENT_HPP


#include "EquipmentDataManager.hpp"

class LootableEquipmentManager
{
public:
	LootableEquipmentManager(EquipmentDataManager* _EquipmentDataManager); 
	~LootableEquipmentManager();
	void LoadLootableEquipmentManager(EquipmentDataManager* _equipmentDataManager);
	DroppableEquipment LootRandomEquipment();
	void DeleteEquipmentFromLootTable(vector<DroppableEquipment> _startingEquipment);
	void DeleteEquipmentFromLootTable(DroppableEquipment _deleteEquipment);
	void ReplaceEquipmentInLootTable(DroppableEquipment _equipementToReplace);
	static vector<DroppableEquipment> lootableEquipment;
private:
	//int* demiTurnNbr; // IR ALICE
};

static bool operator == (DroppableEquipment d1, DroppableEquipment d2);
#endif //LOOTABLEEQUIPMENT_HPP