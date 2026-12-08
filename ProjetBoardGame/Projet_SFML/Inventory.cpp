#include "Inventory.hpp"




//Entirely Made by Kilian

InventoryManager::InventoryManager(string _texturePath) : texture(_texturePath), sprite(texture), caseSprite(caseTexture)
{
	float width = (float)texture.getSize().x;
	float height = (float)texture.getSize().y;

	sprite.setOrigin(sf::Vector2f(width / 2.f, height / 2.f));
	//sprite.setScale(sf::Vector2f(0.50f, 0.50f));

	if (!caseTexture.loadFromFile("Assets/EquippedInventory/ItemContainer2.png"))
	{
		std::cout << "Impossible de charger ItemContainer.png" << std::endl;
		return;
	}

	InitCasePosition();
}

InventoryManager::~InventoryManager()
{
}

void InventoryManager::ShowCases()
{
	//Console visualization of the inventory cases
	for (int row = 0; row < MAX_ROW; row++)
	{
		for (int col = 0; col < MAX_COL; col++)
		{
			std::cout << caseArray[row][col].isUsed << " ";
		}
		std::cout << std::endl;
	}
}

void InventoryManager::SetPosition(sf::Vector2f _position)
{
	sprite.setPosition(_position + sf::Vector2f(-300, 150));
	InitCasePosition();
}

void InventoryManager::InitCasePosition()
{
	// Initialize the positions of the inventory cases based on the inventory sprite's position and scale
	sf::Vector2f scale = sprite.getScale();
	caseSprite.setScale(scale);
	sf::FloatRect bounds = sprite.getGlobalBounds();

	// Placing the position of the cases based on the inventory sprite's position and scale
	for (int row = 0; row < MAX_ROW; row++)
	{
		for (int col = 0; col < MAX_COL; col++)
		{
			InventoryCase& cell = caseArray[row][col];

			cell.position.x = bounds.position.x + col * CASE_WIDTH * scale.x;
			cell.position.y = bounds.position.y + (HEADER_HEIGHT + row * CASE_HEIGHT) * scale.y;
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

	sf::Vector2f scale = sprite.getScale();

	// Draw the background of the equipped equipment cases
	for (int row = 0; row < MAX_ROW; row++)
	{
		for (int col = 0; col < MAX_COL; col++)
		{
			InventoryCase& cell = caseArray[row][col];
			if (!cell.hasEquipment)
			{
				continue;
			}

			//-2 for the offset on X
			caseSprite.setTextureRect(sf::IntRect({ 0, 0 }, { (int)CASE_WIDTH * cell.size - 2, (int)CASE_HEIGHT_WITH_OFFSET }));
			caseSprite.setPosition(cell.position + sf::Vector2f(scale.x, 3.5f * scale.y));
			_window.draw(caseSprite);
		}
	}
	if (isEquipementTaken)
	{
		sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
		sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);
		caseSprite.setTextureRect(sf::IntRect({ 0, 0 }, { (int)CASE_WIDTH * equipementTaken->GetCaseSize(), (int)CASE_HEIGHT_WITH_OFFSET }));
		caseSprite.setPosition(worldPos);
		_window.draw(caseSprite);
	}
}

void InventoryManager::Update(sf::RenderWindow& _window, float _dt)
{
	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);

	if (isEquipementTaken)
	{
		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
		{
			if (SetEquipmentToCase(equipementTaken, GetCellIndexAtPosition(worldPos)))
			{
				isEquipementTaken = false;
			}
			else
			{
				isEquipementTaken = true;
			}
		}
	}

	for (int row = 0; row < MAX_ROW; row++)
	{
		for (int col = 0; col < MAX_COL; col++)
		{
			InventoryCase& cell = caseArray[row][col];
			if (!cell.hasEquipment)
			{
				continue;
			}

			if (!isEquipementTaken)
			{
				sf::IntRect rect = sf::IntRect({ int(cell.position.x),int(cell.position.y) }, { (int)CASE_WIDTH * cell.size - 2, (int)CASE_HEIGHT_WITH_OFFSET });
				if (rect.contains(sf::Vector2i(worldPos.x, worldPos.y)))
				{
					if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
					{
						equipementTaken = cell.equipment;
						UnequipEquipment(cell.index);
						isEquipementTaken = true;
					}
				}
			}
		}
	}

}

int InventoryManager::GetCellIndexAtPosition(sf::Vector2f position)
{
	for (int row = 0; row < MAX_ROW; row++)
	{
		for (int col = 0; col < MAX_COL; col++)
		{
			InventoryCase& cell = caseArray[row][col];
			sf::IntRect rect = sf::IntRect({ int(cell.position.x),int(cell.position.y) }, { (int)CASE_WIDTH * cell.size - 2, (int)CASE_HEIGHT_WITH_OFFSET });
			if (rect.contains(sf::Vector2i(position)))
			{
				std::cout << "cell index " << col + row * MAX_COL << std::endl;
				return col + row * MAX_COL;
			}
		}
	}
	return -1;
}

void InventoryManager::SetSecondRowUnlocked(bool _value)
{
	isSecondRowUnlocked = _value;
}

void InventoryManager::SetThirdRowUnlocked(bool _value)
{
	isThirdRowUnlocked = _value;

}

bool InventoryManager::SetEquipmentToCase(Equipment* _equipment, int _Index)
{
	if (_Index < 0 || _Index >= MAX_ROW * MAX_COL)
	{
		std::cout << "Index invalide" << std::endl;
		return false;
	}

	//Checking if the equipment can be placed in the second or third row and if they fit in the available space
	if ((!isSecondRowUnlocked && _Index > 5) || (!isThirdRowUnlocked && _Index > 11))
	{
		std::cout << "Vous n'avez pas accez a cette ligne" << std::endl;
		return false;
	}

	int row = _Index / MAX_COL;
	int col = _Index % MAX_COL;
	int size = _equipment->GetCaseSize();


	// checking if there is enough space in the row for the equipment to be placed
	if (size < 1 || col + size > MAX_COL)
	{
		std::cout << "Pas assez de place sur la ligne" << std::endl;
		return false;
	}

	//added && c < 6 to force the safety otherwise visual isn't happy happy
	for (int c = col; c < col + size && c < MAX_COL; c++)
	{
		if (caseArray[row][c].isUsed)
		{
			std::cout << "Case deja utilisee" << std::endl;
			return false;
		}
	}

	// Set the equipment to the case and mark the used cases
	InventoryCase& cell = caseArray[row][col];
	caseSprite.setTexture(caseTexture);
	caseSprite.setTextureRect(sf::IntRect({ 0, 0 }, { (int)CASE_WIDTH * size - 2, (int)CASE_HEIGHT_WITH_OFFSET }));

	cell.size = size;
	cell.index = _Index;
	cell.equipment = _equipment;
	cell.hasEquipment = true;

	//added && c < 6 to force the safety otherwise visual isn't happy happy
	for (int c = col; c < col + size && c < MAX_COL; c++)
	{
		// Mark the used cases and set the main case address for the equiment
		caseArray[row][c].isUsed = true;
		caseArray[row][c].mainCaseAddress = &cell;
	}

	std::cout << "Equipement placer a: " << _Index << std::endl;
	return true;
}

void InventoryManager::UnequipEquipment(int _Index)
{
	// Checking if the Index is in the valid range of the inventory cases
	if (_Index < 0 || _Index >= MAX_ROW * MAX_COL)
	{
		return;

	}

	int row = _Index / MAX_COL;
	int col = _Index % MAX_COL;

	InventoryCase& selectedCell = caseArray[row][col];

	InventoryCase* main = selectedCell.mainCaseAddress;

	// Checking if the selected case is the main case of the equipment or if it is a case that is a part of the equipment
	if (main == nullptr)
	{
		if (!selectedCell.hasEquipment)
		{
			return;
		}
		main = &selectedCell;
	}


	int mainIndex = main->index;

	row = mainIndex / MAX_COL;

	col = mainIndex % MAX_COL;
	int size = main->size;

	// Mark the used cases as not used and remove the equipment from the main case

	for (int i = 0; i < size && col + i < MAX_COL; i++)
	{
		InventoryCase& cell = caseArray[row][col + i];
		cell.hasEquipment = false;
		cell.isUsed = false;
		cell.equipment = nullptr;
		cell.mainCaseAddress = nullptr;
	}

	main->size = 1;
}