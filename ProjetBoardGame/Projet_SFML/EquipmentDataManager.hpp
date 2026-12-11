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
#ifndef EQUIPMENTDATAMANAGER_HPP
#define EQUIPMENTDATAMANAGER_HPP

#include "Common.h"
#include <fstream> 
#include <sstream> 

using namespace std;

class EquipmentDataManager
{
public:
	EquipmentDataManager();
	~EquipmentDataManager();
	//void LoadEquipmentDataManager();
	int GetEquipmentInfo(EquipmentName _name, int _size, EquipmentRarity _rarity, EquipmentInfo _info);
	int GetEquipmentInfo(DroppableEquipment _droppableEquipment, EquipmentInfo _info);
	int GetEquipmentInfo(Equipment _equipment, EquipmentInfo _info);
	vector<EquipmentName> tableauEnumName;
private:

	std::fstream inFile;
	vector<int> equipmentData;

	#pragma region Const_Def

	// The value to return back to the next line
	static const int returnLine = 22;

	/*+1 is the number of time he is in the drop table
	+ 2 weapon : is the damage to the first target
		armor : is the reduction damage
	+ 3 weapon : is the damage split to the other target
		armor : is the thorn inflect
	+ 4 weapon : is the reduction damage
		armor : is the hp gain
	+ 5 is the cost of the equiement
	+ 6 % Uncommon
	+ 7 % Rare
	+ 8 % Epic
	+ 9 % Legendary
	+ 10 weapon : is the Uncommon damage to the first target
		armor : is the Uncommon reduction damage
	+ 11 weapon : is the Uncommon damage split to the other target
		armor : is the Uncommon thorn inflect
	+ 12 weapon : is the Uncommon reduction damage
		armor : is the Uncommon hp gain
	+ 13 weapon : is the Rare damage to the first target
		armor : is the Rare reduction damage
	+ 14 weapon : is the Rare damage split to the other target
		armor : is the Rare thorn inflect
	+ 15 weapon : is the Rare reduction damage
		armor : is the Rare hp gain
	+ 16 weapon : is the Epic damage to the first target
		armor : is the Epic reduction damage
	+ 17 weapon : is the Epic damage split to the other target
		armor : is the Epic thorn inflect
	+ 18 weapon : is the Epic reduction damage
		armor : is the Epic hp gain
	+ 19 weapon : is the Legendary damage to the first target
		armor : is the Legendary reduction damage
	+ 20 weapon : is the Legendary damage split to the other target
		armor : is the Legendary thorn inflect
	+ 21 weapon : is the Legendary reduction damage
		armor : is the Legendary hp gain*/

	static const int indexDifferentSize = 1;
	static const int indexCommmonWMDamageARDamage = 2;
	static const int indexCommmonWDSplitAThornDamage = 3;
	static const int indexCommmonWDReductionAHPGain = 4;
	static const int indexCost = 5;
	static const int indexUncommonPercent = 6;
	static const int indexRarePercent = 7;
	static const int indexEpicPercent = 8;
	static const int indexLegendaryPercent = 9;
	static const int indexUncommmonWMDamageARDamage = 10;
	static const int indexUncommmonWDSplitAThornDamage = 11;
	static const int indexUncommmonWDReductionAHPGain = 12;
	static const int indexRareWMDamageARDamage = 13;
	static const int indexRareWDSplitAThornDamage = 14;
	static const int indexRareWDReductionAHPGain = 15;
	static const int indexEpicWMDamageARDamage = 16;
	static const int indexEpicWDSplitAThornDamage = 17;
	static const int indexEpicWDReductionAHPGain = 18;
	static const int indexLegendaryWMDamageARDamage = 19;
	static const int indexLegendaryWDSplitAThornDamage = 20;
	static const int indexLegendaryWDReductionAHPGain = 21;

	#pragma endregion Const_Def
};

static bool IsSizePossible(EquipmentName _name, int _size);
static bool IsBackSlashN(char c);

#endif // !EQUIPMENTDATAMANAGER_HPP
