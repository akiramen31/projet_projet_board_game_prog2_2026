#include "EquippedInventory.hpp"

InventoryManager::InventoryManager()
{}

InventoryManager::~InventoryManager()
{}


void InventoryManager::ShowCases()
{
	for (int i = 0; i < 6; i++)
	{
		std::cout << caseArray[0][i].isUsed<< " ";
	}
	std::cout << std::endl;

	for (int i = 0; i < 6; i++)
	{
		std::cout << caseArray[1][i].isUsed << " ";

	}
	std::cout << std::endl;
	for (int i = 0; i < 6; i++)
	{
		std::cout << caseArray[2][i].isUsed << " ";

	}
	std::cout << std::endl;

}

void InventoryManager::SetEquipmentToCase(Equipment* _equipment, int _Index)
{
	if (_Index < 0 || _Index >= 3 * 6)
	{
		std::cout << "Index invalide" << std::endl;
		return;
	}

	if (!isSecondRowUnlocked && _Index > 5 || !isThirdRowUnlocked && _Index > 11)
	{
		std::cout << "Vous n'avez pas accez a cette ligne" << std::endl;
		return;
	}
	int row = _Index / 6;
	int col = _Index % 6;

	int size = _equipment->GetCaseSize();

	if (size < 1 || col + size > 6)
	{
		std::cout << "Pas assez de place sur la ligne" << std::endl;
		return;
	}

	for (int c = col; c < col + size && c < 6; c++)
	{
		if (caseArray[row][c].hasEquipment || caseArray[row][c].isUsed)
		{
			std::cout << "Case deja utilisee" << std::endl;
			return;
		}
	}

	caseArray[row][col].equipment = _equipment;
	caseArray[row][col].hasEquipment = true;

	for (int c = col; c < col + size && c < 6; c++)
	{
		caseArray[row][c].isUsed = true;
	}

	std::cout << "Equipement placer a: " << _Index << std::endl;
}
