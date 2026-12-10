// Biggest part made by : Alice
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//

#include "LootableEquipment.hpp"

vector<DroppableEquipment> LootableEquipmentManager::lootableEquipment;

LootableEquipmentManager::LootableEquipmentManager(EquipmentDataManager* _equipmentDataManager)
{
}

void LootableEquipmentManager::LoadLootableEquipmentManager(EquipmentDataManager* _equipmentDataManager)
{
	//demiTurnNbr = nullptr; // IR ALICE
	bool flagExcludedValue = false;
	DroppableEquipment tempEquipment;

	for (unsigned int i = 0; i < _equipmentDataManager->tableauEnumName.size(); i++)
	{
		for (int tempSize = 1; tempSize < 5; tempSize++)
		{
			flagExcludedValue = false;
			if (tempSize == 4 && _equipmentDataManager->tableauEnumName[i] != SPEAR)
			{
				flagExcludedValue = true;
			}
			if (tempSize < 3 && _equipmentDataManager->tableauEnumName[i] == SPEAR)
			{
				flagExcludedValue = true;
			}
			if (_equipmentDataManager->tableauEnumName[i] == MONOSPELL && tempSize != 1)
			{
				flagExcludedValue = true;
			}
			if (_equipmentDataManager->tableauEnumName[i] == DAGGER && tempSize == 3)
			{
				flagExcludedValue = true;
			}
			if (tempSize < 2 && _equipmentDataManager->tableauEnumName[i] == SPIKE_SHIELD)
			{
				flagExcludedValue = true;
			}
			if (!flagExcludedValue)
			{
				tempEquipment.equipmentName = _equipmentDataManager->tableauEnumName[i];
				tempEquipment.size = tempSize;
				tempEquipment.equipmentRarity = COMMON_RARITY;
				lootableEquipment.push_back(tempEquipment);
			}
		}
	}
}
LootableEquipmentManager::~LootableEquipmentManager()
{
}

bool operator == (DroppableEquipment d1, DroppableEquipment d2)
{
	if (d1.equipmentName == d2.equipmentName && d1.size == d2.size)
	{
		return true;
	}
	return false;
}

DroppableEquipment LootableEquipmentManager::LootRandomEquipment()
{
	DroppableEquipment tempDroppedEquipment;
	if (lootableEquipment.size() == 0)
	{
		tempDroppedEquipment.equipmentName = SWORD;
		tempDroppedEquipment.size = 1;
		tempDroppedEquipment.equipmentRarity = LEGENDARY_RARITY;
	}
	else
	{
		//return a bugged item to tell team there's no more item
		bool flagItemAvailable = false; // to delete
		EquipmentRarity tempRarity = LEGENDARY_RARITY;
		int randomValue = ((rand() % 21) + 1);
		// FROM IR ALICE TO
		/*if (*demiTurnNbr == 1)
		{
			tempRarity = COMMON_RARITY;
		}
		if (*demiTurnNbr == 2)
		{
			if (tempRarity < 17)
			{
				tempRarity = UNCOMMON_RARITY;
			}
			else
			{
				tempRarity = COMMON_RARITY;
			}
		}
		if (*demiTurnNbr == 3)
		{
			if (tempRarity < 5)
			{
				tempRarity = COMMON_RARITY;
			}
			else if (tempRarity < 19)
			{
				tempRarity = UNCOMMON_RARITY;
			}
			else
			{
				tempRarity = RARE_RARITY;
			}
		}
		if (*demiTurnNbr == 4)
		{
			if (tempRarity < 18)
			{
				tempRarity = UNCOMMON_RARITY;
			}
			else
			{
				tempRarity = RARE_RARITY;
			}
		}
		if (*demiTurnNbr == 5)
		{
			if (tempRarity < 16)
			{
				tempRarity = UNCOMMON_RARITY;
			}
			else
			{
				tempRarity = RARE_RARITY;
			}
		}
		if (*demiTurnNbr == 6)
		{
			if (tempRarity < 9)
			{
				tempRarity = UNCOMMON_RARITY;
			}
			else if (tempRarity < 19)
			{
				tempRarity = RARE_RARITY;
			}
			else
			{
				tempRarity = EPIC_RARITY;
			}
		}
		if (*demiTurnNbr == 7)
		{
			if (tempRarity < 5)
			{
				tempRarity = EPIC_RARITY;
			}
			else
			{
				tempRarity = RARE_RARITY;
			}
		}
		if (*demiTurnNbr == 8)
		{
			if (tempRarity < 9)
			{
				tempRarity = EPIC_RARITY;
			}
			else
			{
				tempRarity = RARE_RARITY;
			}
		}*/
		// TO IR ALICE

		// Get the index of the item we drop
		int index = rand() % (lootableEquipment.size());
		//get his iterator to delete him after we store his info
		vector<DroppableEquipment>::iterator iteratorDroppableEquipment = (lootableEquipment.begin() + index);
		// Store him with COMMON as a rarity by default
		tempDroppedEquipment = lootableEquipment[index];
		// Delete him from the vector so we don't drop it
		lootableEquipment.erase(iteratorDroppableEquipment);


		tempDroppedEquipment.equipmentRarity = tempRarity;
	}
	return tempDroppedEquipment;

}
void LootableEquipmentManager::DeleteEquipmentFromLootTable(DroppableEquipment _deleteEquipment)
{
	//for (unsigned int i = 0 ; i < lootableEquipment.size(); i++)
	//{
	//	if (lootableEquipment[i] == _deleteEquipment)
	//	{
	//		vector<DroppableEquipment>::iterator iteratorDroppableEquipment = (lootableEquipment.begin() + i);
	//		lootableEquipment.erase(iteratorDroppableEquipment);
	//	}
	//}
	for (auto it = lootableEquipment.begin(); it != lootableEquipment.end(); )
	{
		if (*it == _deleteEquipment) 
		{
			it = lootableEquipment.erase(it); 
		}
		else
		{
			++it;
		}
	}
}


void LootableEquipmentManager::DeleteEquipmentFromLootTable(vector<DroppableEquipment> _startingEquipment)
{
	for (unsigned int i = 0; i < _startingEquipment.size(); i++)
	{
		DeleteEquipmentFromLootTable(_startingEquipment[i]);
	}
}

void LootableEquipmentManager::ReplaceEquipmentInLootTable(DroppableEquipment _equipementToReplace)
{
	lootableEquipment.push_back(_equipementToReplace);
}