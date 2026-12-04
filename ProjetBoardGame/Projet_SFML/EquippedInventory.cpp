#include "EquippedInventory.hpp"

InventoryManager::InventoryManager(string _texturePath) : texture(_texturePath), sprite(texture)
{
	float width = texture.getSize().x;
	float height = texture.getSize().y;
	sprite.setOrigin(sf::Vector2f(width / 2, height / 2));
	sprite.setScale(sf::Vector2f(0.50f, 0.50f));
}

InventoryManager::~InventoryManager()
{
}


void InventoryManager::ShowCases()
{
	for (int i = 0; i < 6; i++)
	{
		std::cout << caseArray[0][i].isUsed << " ";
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

void InventoryManager::SetPosition(sf::Vector2f _position)
{
	sprite.setPosition(_position);
}

sf::Sprite InventoryManager::GetInventorySprite()
{
	return sprite;
}

sf::Texture InventoryManager::GetInventoryTexture()
{
	return texture;
}

void InventoryManager::Draw(sf::RenderWindow& _window)
{
	_window.draw(sprite);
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
