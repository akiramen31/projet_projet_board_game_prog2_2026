#include "Common.h"
#include "Equipment.hpp"
typedef struct InventoryCase
{

	Equipment* equipment = nullptr;
	bool hasEquipment = false;
	bool isUsed = false;
	int index;

}InventoryCase;

class InventoryManager
{
public:
	InventoryManager();
	~InventoryManager();
	InventoryCase caseArray[3][6];
	bool isSecondRowUnlocked = false;
	bool isThirdRowUnlocked = false;
	void SetEquipmentToCase(Equipment* _equipment, int _Index);
	void ShowCases();
private:

};

