#include "Common.h"
#include "Equipment.hpp"
typedef struct InventoryCase
{
	
	Equipment* equipment = nullptr;
	bool hasEquipment = false;
	bool isUsed = false;
	int index;

}InventoryCase;



void SetEquipmentToCase(Equipment* _equipment,int _Index);
void InitInventoryRows();
void ShowCases();

