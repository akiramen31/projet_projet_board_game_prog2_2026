#include "EquippedInventory.hpp"

//Entirely Made by Kilian
InventoryManager::InventoryManager(string _texturePath) : texture(_texturePath), sprite(texture)
{
	float width = (float)texture.getSize().x;
	float height = (float)texture.getSize().y;
	sprite.setOrigin(sf::Vector2f(width / 2.f, height / 2.f));
	sprite.setScale(sf::Vector2f(0.50f, 0.50f));
	InitCasePosition();
}

InventoryManager::~InventoryManager()
{
}

void InventoryManager::ShowCases()
{
	for (int row = 0; row < 3; row++)
	{
		for (int col = 0; col < 6; col++)
		{
			std::cout << caseArray[row][col].isUsed << " ";
		}
		std::cout << std::endl;
	}
}

void InventoryManager::SetPosition(sf::Vector2f _position)
{
	sprite.setPosition(_position);
	InitCasePosition();
}

void InventoryManager::InitCasePosition()
{
	float headerHeight = 42.f;
	float caseWidth = 53.f;
	float caseHeight = 46.f;

	sf::Vector2f scale = sprite.getScale();
	sf::FloatRect bounds = sprite.getGlobalBounds();

	for (int row = 0; row < 3; row++)
	{
		for (int col = 0; col < 6; col++)
		{
			InventoryCase& cell = caseArray[row][col];

			cell.position.x = bounds.position.x + col * caseWidth * scale.x;
			cell.position.y = bounds.position.y + (headerHeight + row * caseHeight) * scale.y;

			cell.sprite.setPosition(cell.position + sf::Vector2f(1.f * scale.x, 3.5f * scale.y));
			cell.sprite.setScale(scale);
		}
	}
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

	for (int row = 0; row < 3; row++)
	{
		for (int col = 0; col < 6; col++)
		{
			if (caseArray[row][col].hasEquipment)
			{
				_window.draw(caseArray[row][col].sprite);
			}
		}
	}
}
void InventoryManager::SetSecondRowUnlocked(bool _value)
{
	isSecondRowUnlocked = _value;
}

void InventoryManager::SetThirdRowUnlocked(bool _value)
{
	isThirdRowUnlocked = _value;

}

void InventoryManager::SetEquipmentToCase(Equipment* _equipment, int _Index)
{
	if (_Index < 0 || _Index >= 3 * 6)
	{
		std::cout << "Index invalide" << std::endl;
		return;
	}

	if ((!isSecondRowUnlocked && _Index > 5) || (!isThirdRowUnlocked && _Index > 11))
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

	for (int c = col; c < col + size; c++)
	{
		if (caseArray[row][c].isUsed)
		{
			std::cout << "Case deja utilisee" << std::endl;
			return;
		}
	}

	InventoryCase& cell = caseArray[row][col];

	if (!cell.texture.loadFromFile("Assets/EquippedInventory/ItemContainer.png"))
	{
		std::cout << "Impossible de charger ItemContainer.png" << std::endl;
		return;
	}

	cell.sprite.setTextureRect(sf::IntRect({ 0, 0 }, { 53 * size - 2, 39 }));
	cell.equipment = _equipment;
	cell.hasEquipment = true;

	for (int c = col; c < col + size; c++)
	{
		caseArray[row][c].isUsed = true;
	}

	std::cout << "Equipement placer a: " << _Index << std::endl;
}