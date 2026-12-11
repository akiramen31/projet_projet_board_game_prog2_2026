// Biggest part made by : Alice
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//

#include "EquipmentDataManager.hpp"
#include "Equipment.hpp"

/// <summary>
/// Ask if the equipment can have this size maybe put it in a IF before buildig and item (look console to see the error if item isn't build)
/// </summary>
/// <param name="_name">Name of the equipment to test</param>
/// <param name="_size">Size of the equipment you want to try</param>
/// <returns></returns>
static bool IsSizePossible(EquipmentName _name, int _size)
{
	if (_size < 1)
	{
		std::cout << "This size didn't exist : lower 1 size isn't possible. pls enter 1,2,3 or 4" << endl;
		return false;
	}
	if (_size > 4)
	{
		std::cout << "This size didn't exist : higger 4 size isn't possible. pls enter 1,2,3 or 4" << endl;
		return false;
	}
	if (_size == 4 && _name != SPEAR)
	{
		std::cout << "this Equipment didn't have this size : Only SPEAR have 4 in size" << endl;
		return false;
	}
	if (_size < 3 && _name == SPEAR)
	{
		std::cout << "this equipment didn't have this size : SPEAR only have 3 or 4 in size" << endl;
		return false;
	}
	if (_name == MONOSPELL && _size != 1)
	{
		std::cout << "this equipment didn't have this size : MONOSPELL is only a size 1" << endl;
		return false;
	}
	if (_name == DAGGER && _size == 3)
	{
		std::cout << "this equipment didn't have this size : DAGGER is only a size 1 or 2" << endl;
		return false;
	}
	if (_size == 1 && _name == SPIKE_SHIELD)
	{
		std::cout << "this equipment didn't have this size : SPEAR only have 3 or 4 in size" << endl;
		return false;
	}
	return true;
}

static bool IsBackSlashN(char c)
{
	switch (c)
	{
	case '\n':
		return true;
	default:
		return false;
	}
}

EquipmentDataManager::EquipmentDataManager()
{
	tableauEnumName.push_back(SWORD);
	tableauEnumName.push_back(SCIMITAR);
	tableauEnumName.push_back(DAGGER);
	tableauEnumName.push_back(SPEAR);
	tableauEnumName.push_back(AXE);
	tableauEnumName.push_back(MULTISPELL);
	tableauEnumName.push_back(MONOSPELL);
	tableauEnumName.push_back(HELMET);
	tableauEnumName.push_back(CHESTPLATE);
	tableauEnumName.push_back(SHIELD);
	tableauEnumName.push_back(SPIKE_SHIELD);

	inFile.open("Assets/Equipment_Data.csv", ios::in);
	string line, word, temp;


	while (inFile >> temp)
	{

		EquipmentDataManager::equipmentData.clear();


		getline(inFile, line);

		bool isAlreadyWrited = false;
		while (getline(inFile, word, ',') || (getline(inFile, word, '\n')))
		{

			// IR PROBLEME BE CAREFULL NEED TO REPEAR IT FROM word[second value] to word[Last-1] with an if before for word[last] {word.pop_back()}
			if (IsBackSlashN(word[1]))
			{
				word.pop_back();
				word.pop_back();
				word.erase(std::remove_if(word.begin(), word.end(), &IsBackSlashN), word.end());
				if (word != "")
				{
					equipmentData.push_back(std::stoi(word));
				}
				isAlreadyWrited = true;
			}
			if (!isAlreadyWrited)
			{
				if (word != "")
				{
					equipmentData.push_back(std::stoi(word));
				}
			}
			isAlreadyWrited = false;
		}
	}
	inFile.close();
}

EquipmentDataManager::~EquipmentDataManager()
{}

/// <summary>
/// Get the info of any equipments you wish if 2222 is return that mean you've call somethings wrong 
/// </summary>
/// <param name="_name">Send an EquipmentName type for the equipment you want info of</param>
/// <param name="_size">Send the Case size that the equipment you want info take</param>
/// <param name="_info">Send the type of EquipmentInfo you want</param>
/// <param name="_rarity">Send the EquipmentRarity of the equipment you want</param>
/// <returns></returns>
int EquipmentDataManager::GetEquipmentInfo(EquipmentName _name, int _size, EquipmentRarity _rarity, EquipmentInfo _info)
{
	if (!IsSizePossible(_name, _size))
	{
		return 2222;
	}
	int equipmentDataID = 0;
	int lineEquipment = 0;

	if (_name != SPEAR && _name != SPIKE_SHIELD)
	{
		lineEquipment = _name + _size - 1;
	}
	else if (_name == SPIKE_SHIELD)
	{
		lineEquipment = _name + _size - 2;
	}
	else if (_name == SPEAR)
	{
		lineEquipment = _name + _size - 3;
	}

	equipmentDataID = (equipmentDataID + (returnLine * lineEquipment));
	if (_info == NUMBER_OF_SPAWN)
	{
		return equipmentData[(equipmentDataID + indexDifferentSize)];
	}
	if (_info == COST)
	{
		return equipmentData[(equipmentDataID + indexCost)];
	}
	if (_info == UNCOMMON_PERCENT)
	{
		return equipmentData[(equipmentDataID + indexUncommonPercent)];
	}
	if (_info == RARE_PERCENT)
	{
		return equipmentData[(equipmentDataID + indexRarePercent)];
	}
	if (_info == EPIC_PERCENT)
	{
		return equipmentData[(equipmentDataID + indexEpicPercent)];
	}
	if (_info == LEGENDARY_PERCENT)
	{
		return equipmentData[(equipmentDataID + indexLegendaryPercent)];
	}

	switch (_name)
	{
	case SWORD:
	case SCIMITAR:
	case DAGGER:
	case SPEAR:
	case AXE:
	case MULTISPELL:
	case MONOSPELL:
		if ((EquipmentInfo)_info == (EquipmentInfo)WEAPON_FIRST_TARGET_DAMAGE)
		{
			return equipmentData[(equipmentDataID + WEAPON_FIRST_TARGET_DAMAGE + _rarity)];
		}
		if ((EquipmentInfo)_info == (EquipmentInfo)WEAPON_SPLIT_DAMAGE)
		{
			return equipmentData[(equipmentDataID + WEAPON_SPLIT_DAMAGE + _rarity)];
		}
		if ((EquipmentInfo)_info == (EquipmentInfo)WEAPON_REDUCTION_DAMAGE)
		{
			return equipmentData[(equipmentDataID + WEAPON_REDUCTION_DAMAGE + _rarity)];
		}
		break;
	case HELMET:
	case CHESTPLATE:
	case SHIELD:
	case SPIKE_SHIELD:
		if ((EquipmentInfo)_info == (EquipmentInfo)ARMOR_REDUCTION_DAMAGE)
		{
			return equipmentData[(equipmentDataID + ARMOR_REDUCTION_DAMAGE + _rarity)];
		}
		if ((EquipmentInfo)_info == (EquipmentInfo)ARMOR_COUNTER_DAMAGE)
		{
			return equipmentData[(equipmentDataID + ARMOR_COUNTER_DAMAGE + _rarity)];
		}
		if ((EquipmentInfo)_info == (EquipmentInfo)ARMOR_HP_GAIN)
		{
			return equipmentData[(equipmentDataID + ARMOR_HP_GAIN + _rarity)];
		}
		break;
	default:
		break;
	}

	std::cout << "Param out of expected range" << endl;
	return 2222;
}

int EquipmentDataManager::GetEquipmentInfo(DroppableEquipment _droppableEquipment, EquipmentInfo _info)
{
	if (!IsSizePossible(_droppableEquipment.equipmentName, _droppableEquipment.size))
	{
		return 2222;
	}
	int equipmentDataID = 0;
	int lineEquipment = 0;

	if (_droppableEquipment.equipmentName != SPEAR && _droppableEquipment.equipmentName != SPIKE_SHIELD)
	{
		lineEquipment = _droppableEquipment.equipmentName + _droppableEquipment.size - 1;
	}
	else if (_droppableEquipment.equipmentName == SPIKE_SHIELD)
	{
		lineEquipment = _droppableEquipment.equipmentName + _droppableEquipment.size - 2;
	}
	else if (_droppableEquipment.equipmentName == SPEAR)
	{
		lineEquipment = _droppableEquipment.equipmentName + _droppableEquipment.size - 3;
	}

	equipmentDataID = (equipmentDataID + (returnLine * lineEquipment));
	if (_info == NUMBER_OF_SPAWN)
	{
		return equipmentData[(equipmentDataID + indexDifferentSize)];
	}
	if (_info == COST)
	{
		return equipmentData[(equipmentDataID + indexCost)];
	}
	if (_info == UNCOMMON_PERCENT)
	{
		return equipmentData[(equipmentDataID + indexUncommonPercent)];
	}
	if (_info == RARE_PERCENT)
	{
		return equipmentData[(equipmentDataID + indexRarePercent)];
	}
	if (_info == EPIC_PERCENT)
	{
		return equipmentData[(equipmentDataID + indexEpicPercent)];
	}
	if (_info == LEGENDARY_PERCENT)
	{
		return equipmentData[(equipmentDataID + indexLegendaryPercent)];
	}

	switch (_droppableEquipment.equipmentName)
	{
	case SWORD:
	case SCIMITAR:
	case DAGGER:
	case SPEAR:
	case AXE:
	case MULTISPELL:
	case MONOSPELL:
		if ((EquipmentInfo)_info == (EquipmentInfo)WEAPON_FIRST_TARGET_DAMAGE)
		{
			return equipmentData[(equipmentDataID + WEAPON_FIRST_TARGET_DAMAGE + _droppableEquipment.equipmentRarity)];
		}
		if ((EquipmentInfo)_info == (EquipmentInfo)WEAPON_SPLIT_DAMAGE)
		{
			return equipmentData[(equipmentDataID + WEAPON_SPLIT_DAMAGE + _droppableEquipment.equipmentRarity)];
		}
		if ((EquipmentInfo)_info == (EquipmentInfo)WEAPON_REDUCTION_DAMAGE)
		{
			return equipmentData[(equipmentDataID + WEAPON_REDUCTION_DAMAGE + _droppableEquipment.equipmentRarity)];
		}
		break;
	case HELMET:
	case CHESTPLATE:
	case SHIELD:
	case SPIKE_SHIELD:
		if ((EquipmentInfo)_info == (EquipmentInfo)ARMOR_REDUCTION_DAMAGE)
		{
			return equipmentData[(equipmentDataID + ARMOR_REDUCTION_DAMAGE + _droppableEquipment.equipmentRarity)];
		}
		if ((EquipmentInfo)_info == (EquipmentInfo)ARMOR_COUNTER_DAMAGE)
		{
			return equipmentData[(equipmentDataID + ARMOR_COUNTER_DAMAGE + _droppableEquipment.equipmentRarity)];
		}
		if ((EquipmentInfo)_info == (EquipmentInfo)ARMOR_HP_GAIN)
		{
			return equipmentData[(equipmentDataID + ARMOR_HP_GAIN + _droppableEquipment.equipmentRarity)];
		}
		break;
	default:
		break;
	}

	std::cout << "Param out of expected range" << endl;
	return 2222;
}

int EquipmentDataManager::GetEquipmentInfo(Equipment _equipment, EquipmentInfo _info)
{
	if (!IsSizePossible(_equipment.GetName(), _equipment.GetCaseSize()))
	{
		return 2222;
	}
	int equipmentDataID = 0;
	int lineEquipment = 0;

	if (_equipment.GetName() != SPEAR && _equipment.GetName() != SPIKE_SHIELD)
	{
		lineEquipment = _equipment.GetName() + _equipment.GetCaseSize() - 1;
	}
	else if (_equipment.GetName() == SPIKE_SHIELD)
	{
		lineEquipment = _equipment.GetName() + _equipment.GetCaseSize() - 2;
	}
	else if (_equipment.GetName() == SPEAR)
	{
		lineEquipment = _equipment.GetName() + _equipment.GetCaseSize() - 3;
	}

	equipmentDataID = (equipmentDataID + (returnLine * lineEquipment));
	if (_info == NUMBER_OF_SPAWN)
	{
		return equipmentData[(equipmentDataID + indexDifferentSize)];
	}
	if (_info == COST)
	{
		return equipmentData[(equipmentDataID + indexCost)];
	}
	if (_info == UNCOMMON_PERCENT)
	{
		return equipmentData[(equipmentDataID + indexUncommonPercent)];
	}
	if (_info == RARE_PERCENT)
	{
		return equipmentData[(equipmentDataID + indexRarePercent)];
	}
	if (_info == EPIC_PERCENT)
	{
		return equipmentData[(equipmentDataID + indexEpicPercent)];
	}
	if (_info == LEGENDARY_PERCENT)
	{
		return equipmentData[(equipmentDataID + indexLegendaryPercent)];
	}

	switch (_equipment.GetName())
	{
	case SWORD:
	case SCIMITAR:
	case DAGGER:
	case SPEAR:
	case AXE:
	case MULTISPELL:
	case MONOSPELL:
		if ((EquipmentInfo)_info == (EquipmentInfo)WEAPON_FIRST_TARGET_DAMAGE)
		{
			return equipmentData[(equipmentDataID + WEAPON_FIRST_TARGET_DAMAGE + _equipment.GetRarity())];
		}
		if ((EquipmentInfo)_info == (EquipmentInfo)WEAPON_SPLIT_DAMAGE)
		{
			return equipmentData[(equipmentDataID + WEAPON_SPLIT_DAMAGE + _equipment.GetRarity())];
		}
		if ((EquipmentInfo)_info == (EquipmentInfo)WEAPON_REDUCTION_DAMAGE)
		{
			return equipmentData[(equipmentDataID + WEAPON_REDUCTION_DAMAGE + _equipment.GetRarity())];
		}
		break;
	case HELMET:
	case CHESTPLATE:
	case SHIELD:
	case SPIKE_SHIELD:
		if ((EquipmentInfo)_info == (EquipmentInfo)ARMOR_REDUCTION_DAMAGE)
		{
			return equipmentData[(equipmentDataID + ARMOR_REDUCTION_DAMAGE + _equipment.GetRarity())];
		}
		if ((EquipmentInfo)_info == (EquipmentInfo)ARMOR_COUNTER_DAMAGE)
		{
			return equipmentData[(equipmentDataID + ARMOR_COUNTER_DAMAGE + _equipment.GetRarity())];
		}
		if ((EquipmentInfo)_info == (EquipmentInfo)ARMOR_HP_GAIN)
		{
			return equipmentData[(equipmentDataID + ARMOR_HP_GAIN + _equipment.GetRarity())];
		}
		break;
	default:
		break;
	}

	std::cout << "Param out of expected range" << endl;
	return 2222;
}
