#include "Inventory.hpp"

InventoryManager::InventoryManager(string _texturePath) : textureEquiped(_texturePath), spriteEquiped(textureEquiped),
spriteContainer(textureContainer0), spriteContainerInventory(textureContainerInventory0), spriteInventory(textureInventory),
spriteScroll(textureScroll), spriteEquipement(textureEquipments), equipmentTaken(nullptr), newEquipement(nullptr), itemEquipBuffer("Assets/Sound and Music/Alice_item_equip.ogg"),
itemEquipSound(itemEquipBuffer), crossedLineTexture("Assets/EquippedInventory/line_block.png"), crossedLineSprite(crossedLineTexture)
{
	spriteEquiped.setOrigin(sf::Vector2f(0, float(textureEquiped.getSize().y)));

	if (!textureContainer0.loadFromFile("Assets/EquippedInventory/ItemContainer_0.png"))
	{
		std::cout << "Impossible de charger ItemContainer_0.png" << std::endl;
		return;
	}
	if (!textureContainer1.loadFromFile("Assets/EquippedInventory/ItemContainer_1.png"))
	{
		std::cout << "Impossible de charger ItemContainer_1.png" << std::endl;
		return;
	}
	if (!textureContainer2.loadFromFile("Assets/EquippedInventory/ItemContainer_2.png"))
	{
		std::cout << "Impossible de charger ItemContainer_2.png" << std::endl;
		return;
	}
	if (!textureContainer3.loadFromFile("Assets/EquippedInventory/ItemContainer_3.png"))
	{
		std::cout << "Impossible de charger ItemContainer_3.png" << std::endl;
		return;
	}
	if (!textureContainer4.loadFromFile("Assets/EquippedInventory/ItemContainer_4.png"))
	{
		std::cout << "Impossible de charger ItemContainer_4.png" << std::endl;
		return;
	}
	spriteContainer.setTexture(textureContainer0, true);

	if (!textureContainerInventory0.loadFromFile("Assets/EquippedInventory/Baseinventory_Item_0.png"))
	{
		std::cout << "Impossible de charger ItemContainer_0.png" << std::endl;
		return;
	}
	if (!textureContainerInventory1.loadFromFile("Assets/EquippedInventory/Baseinventory_Item_1.png"))
	{
		std::cout << "Impossible de charger ItemContainer_1.png" << std::endl;
		return;
	}
	if (!textureContainerInventory2.loadFromFile("Assets/EquippedInventory/Baseinventory_Item_2.png"))
	{
		std::cout << "Impossible de charger ItemContainer_2.png" << std::endl;
		return;
	}
	if (!textureContainerInventory3.loadFromFile("Assets/EquippedInventory/Baseinventory_Item_3.png"))
	{
		std::cout << "Impossible de charger ItemContainer_3.png" << std::endl;
		return;
	}
	if (!textureContainerInventory4.loadFromFile("Assets/EquippedInventory/Baseinventory_Item_4.png"))
	{
		std::cout << "Impossible de charger ItemContainer_4.png" << std::endl;
		return;
	}
	spriteContainerInventory.setTexture(textureContainerInventory0, true);
	spriteContainerInventory.setOrigin(sf::Vector2f(-1.f, -1.f));

	if (!textureEquipments.loadFromFile("Assets/Equipments.png"))
	{
		std::cout << "Impossible de charger Weapon.png" << std::endl;
		return;
	}
	spriteEquipement.setTexture(textureEquipments, true);
	//spriteEquipement.setOrigin(sf::Vector2f( -4.f, -4.f));

	if (!textureInventory.loadFromFile("Assets/EquippedInventory/Baseinventory.png"))
	{
		std::cout << "Impossible de charger Baseinventory.png" << std::endl;
		return;
	}
	spriteInventory.setTexture(textureInventory, true);
	spriteInventory.setOrigin(sf::Vector2f(float(textureInventory.getSize().x), 0.f));

	if (!textureScroll.loadFromFile("Assets/EquippedInventory/ScrollButton.png"))
	{
		std::cout << "Impossible de charger Baseinventory.png" << std::endl;
		return;
	}

	spriteScroll.setTexture(textureScroll, true);
	spriteScroll.setOrigin(sf::Vector2f(float(textureScroll.getSize().x), float(textureScroll.getSize().y / 2)));

	if (!font.openFromFile(FONT))
	{
		std::cout << "Impossible de charger " << FONT << std::endl;
		return;
	}

	InitCasePosition();
	SetPosition(sf::Vector2f(SCREEN_WIDTH * 1.5, SCREEN_HEIGHT * 0.5));
}

InventoryManager::~InventoryManager()
{}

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
	spriteEquiped.setPosition(_position + sf::Vector2f(-240, 135));
	spriteInventory.setPosition(_position + sf::Vector2f(240, -135));
	spriteScroll.setPosition(_position + sf::Vector2f(240, -135));

	scrollHeigthMax = int(_position.y + 135);
	scrollHeigthMin = int(_position.y - 135);

	InitCasePosition();
}

void InventoryManager::InitCasePosition()
{
	// Initialize the positions of the inventory cases based on the inventory sprite's position and scale
	sf::FloatRect bounds = spriteEquiped.getGlobalBounds();

	// Placing the position of the cases based on the inventory sprite's position and scale
	for (int row = 0; row < MAX_ROW; row++)
	{
		for (int col = 0; col < MAX_COL; col++)
		{
			InventoryCase& cell = caseArray[row][col];

			cell.position.x = bounds.position.x + col * CELL_WIDTH;
			cell.position.y = bounds.position.y + (HEADER_HEIGHT + row * CELL_HEIGHT);
		}
	}
}

void InventoryManager::Draw(sf::RenderWindow& _window)
{
	_window.draw(spriteEquiped);
	if (!isThirdRowUnlocked)
	{
		crossedLineSprite.setPosition({ { (SCREEN_WIDTH * 1.5f) - 239},{ (SCREEN_HEIGHT * 0.5f) + 104}});
		_window.draw(crossedLineSprite);
	}
	if (!isSecondRowUnlocked)
	{
		crossedLineSprite.setPosition({ { (SCREEN_WIDTH * 1.5f) - 239 },{ (SCREEN_HEIGHT * 0.5f) + 74 } });
		_window.draw(crossedLineSprite);
	}

	if (isInventoryShown)
	{
		_window.draw(spriteInventory);
	}

	sf::Vector2f scale = spriteEquiped.getScale();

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

			spriteContainer.setTextureRect(sf::IntRect({ 0, int(CELL_HEIGHT_WITH_OFFSET * (cell.size - 1)) }, { (int)CELL_WIDTH * cell.size, (int)CELL_HEIGHT }));
			spriteContainer.setPosition(cell.position);
			SetTextureFromRarityEquiped(cell.equipment->GetRarity());
			_window.draw(spriteContainer);

			SetTextureForEquipement(cell.equipment->GetName());
			spriteEquipement.setPosition(sf::Vector2f(cell.position.x + CELL_WIDTH / 2, cell.position.y + CELL_HEIGHT / 2));
			spriteEquipement.setOrigin((sf::Vector2f(floor(spriteEquipement.getGlobalBounds().size.x / 2), floor(spriteEquipement.getGlobalBounds().size.y / 2))));
			_window.draw(spriteEquipement);
		}
	}

	sf::Text text(font);
	text.setCharacterSize(50);
	text.setScale(sf::Vector2f(0.125, 0.125));
	text.setOutlineColor(sf::Color::Black);
	text.setOutlineThickness(5.f);

	if (isInventoryShown)
	{
		sf::FloatRect floatRect = spriteInventory.getGlobalBounds();
		sf::FloatRect rect;

		for (int row = 0; row < ROW_INVENTORY; row++)
		{
			for (int col = 0; col < COL_INVENTORY; col++)
			{
				int index = col + row * COL_INVENTORY;

				if ((m_Inventory.find(index) != m_Inventory.end()))
				{
					spriteContainerInventory.setTextureRect(sf::IntRect({ 0, int(CELL_HEIGHT_INVENTORY * (m_Inventory[index]->GetCaseSize() - 1)) }, { (int)CELL_WIDTH_INVENTORY , (int)CELL_HEIGHT_INVENTORY }));
					spriteContainerInventory.setPosition(sf::Vector2f(float(floatRect.position.x + col * CELL_WIDTH_INVENTORY), float(floatRect.position.y + row * CELL_HEIGHT_INVENTORY)));
					SetTextureFromRarityInventory(m_Inventory[index]->GetRarity());
					_window.draw(spriteContainerInventory);

					rect = spriteContainerInventory.getGlobalBounds();

					text.setPosition(sf::Vector2f(float(rect.position.x + rect.size.x / 2), float(rect.position.y)));
					text.setString(EquipementDataToString(m_Inventory[index]));
					if (m_Inventory[index]->GetName() == SPIKE_SHIELD)
					{
						text.setCharacterSize(40);
					}
					else
					{
						text.setCharacterSize(50);
					}
					_window.draw(text);

					SetTextureForEquipement(m_Inventory[index]->GetName());
					spriteEquipement.setPosition(sf::Vector2f(rect.position.x + CELL_WIDTH / 2, rect.position.y + CELL_HEIGHT / 2));
					spriteEquipement.setOrigin(sf::Vector2f(floor(spriteEquipement.getGlobalBounds().size.x / 2), (floor(spriteEquipement.getGlobalBounds().size.y / 2))));
					_window.draw(spriteEquipement);
				}
			}
		}
		_window.draw(spriteScroll);
	}

	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);

	if (spriteEquiped.getGlobalBounds().contains(worldPos) && !isEquipementTaken)
	{

		//itemEquipSound.play();

		text.setPosition(sf::Vector2f(float(worldPos.x), float(worldPos.y)));

		for (int row = 0; row < MAX_ROW; row++)
		{
			for (int col = 0; col < MAX_COL; col++)
			{
				InventoryCase& cell = caseArray[row][col];
				if (!cell.hasEquipment)
				{
					continue;
				}

				sf::IntRect rect = sf::IntRect({ int(cell.position.x),int(cell.position.y) }, { (int)CELL_WIDTH * cell.size, (int)CELL_HEIGHT_WITH_OFFSET });
				if (rect.contains(sf::Vector2i(int(worldPos.x), int(worldPos.y))))
				{
					text.setString(EquipementDataToString(cell.equipment, false));
					text.setOrigin(sf::Vector2f(float(text.getLocalBounds().size.x / 2), float(text.getLocalBounds().size.y)));
					_window.draw(text);
				}
			}
		}
	}

	if (isEquipementTaken)
	{
		//itemEquipSound.play();

		spriteContainer.setTextureRect(sf::IntRect({ 0, int(CELL_HEIGHT_WITH_OFFSET * (equipmentTaken->GetCaseSize() - 1)) }, { (int)CELL_WIDTH * equipmentTaken->GetCaseSize(), (int)CELL_HEIGHT_WITH_OFFSET }));
		sf::Vector2f positionCenter(-16.f, -16.f);
		spriteContainer.setPosition(worldPos + positionCenter);
		SetTextureFromRarityEquiped(equipmentTaken->GetRarity());
		_window.draw(spriteContainer);


		SetTextureForEquipement(equipmentTaken->GetName());
		spriteEquipement.setPosition(sf::Vector2f(worldPos.x + positionCenter.x + CELL_WIDTH / 2, worldPos.y + positionCenter.y + CELL_HEIGHT / 2));
		spriteEquipement.setOrigin(sf::Vector2f(floor(spriteEquipement.getGlobalBounds().size.x / 2), floor(spriteEquipement.getGlobalBounds().size.y / 2)));
		_window.draw(spriteEquipement);
	}

	if (timerNewItem > 0)
	{
		sf::FloatRect rect;

		spriteContainerInventory.setTextureRect(sf::IntRect({ 0, int(CELL_HEIGHT_INVENTORY * (newEquipement->GetCaseSize() - 1)) }, { (int)CELL_WIDTH_INVENTORY , (int)CELL_HEIGHT_INVENTORY }));
		spriteContainerInventory.setPosition(sf::Vector2f(float(SCREEN_WIDTH * 1.5 - CELL_WIDTH_INVENTORY / 2), float(SCREEN_HEIGHT * 0.5 - CELL_HEIGHT_INVENTORY / 2)));
		SetTextureFromRarityInventory(newEquipement->GetRarity());
		_window.draw(spriteContainerInventory);

		rect = spriteContainerInventory.getGlobalBounds();

		text.setPosition(sf::Vector2f(float(rect.position.x + rect.size.x / 2), float(rect.position.y)));
		text.setString(EquipementDataToString(newEquipement));
		if (newEquipement->GetName() == SPIKE_SHIELD)
		{
			text.setCharacterSize(40);
		}
		else
		{
			text.setCharacterSize(50);
		}
		_window.draw(text);

		SetTextureForEquipement(newEquipement->GetName());
		spriteEquipement.setPosition(sf::Vector2f(rect.position.x + CELL_WIDTH / 2, rect.position.y + CELL_HEIGHT / 2));
		spriteEquipement.setOrigin(sf::Vector2f(floor(spriteEquipement.getGlobalBounds().size.x / 2), (floor(spriteEquipement.getGlobalBounds().size.y / 2))));
		_window.draw(spriteEquipement);
	}
}

void InventoryManager::Update(sf::RenderWindow& _window, float _dt, Player* _player)
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::I))
	{
		if (!isKeyPressed)
		{
			ChangeStateShownInventory();
			isKeyPressed = true;
		}
	}
	else
	{
		isKeyPressed = false;
	}

	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);

	if (isEquipementTaken)
	{
		itemEquipSound.play();
		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && !isMousePressed)
		{
			if (spriteEquiped.getGlobalBounds().contains(worldPos))
			{
				if (SetEquipmentToCase(equipmentTaken, GetCellIndexAtPosition(worldPos)))
				{
					isEquipementTaken = false;
					SetNewPlayerMaxHP(_player);
					SetNewPlayerDamage(_player);
					SetNewPlayerReductionPoints(_player);
				}
			}
			else if (spriteInventory.getGlobalBounds().contains(worldPos) && isInventoryShown)
			{
				if (SetEquipmentToInventory(equipmentTaken, GetInventoryIndexAtPosition(worldPos)))
				{
					std::cout << "put at index invetory " << GetInventoryIndexAtPosition(worldPos) << std::endl;
					isEquipementTaken = false;
				}
			}
		}
	}
	else
	{

		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && !isMousePressed)
		{
			if (spriteEquiped.getGlobalBounds().contains(worldPos))
			{
				for (int row = 0; row < MAX_ROW; row++)
				{
					for (int col = 0; col < MAX_COL; col++)
					{
						InventoryCase& cell = caseArray[row][col];
						if (!cell.hasEquipment)
						{
							continue;
						}

						sf::IntRect rect = sf::IntRect({ int(cell.position.x),int(cell.position.y) }, { (int)CELL_WIDTH * cell.size, (int)CELL_HEIGHT_WITH_OFFSET });
						if (rect.contains(sf::Vector2i(int(worldPos.x), int(worldPos.y))))
						{
							equipmentTaken = cell.equipment;
							UnequipEquipment(cell.index);
							isEquipementTaken = true;
						}

						SetNewPlayerMaxHP(_player);
						SetNewPlayerDamage(_player);
						SetNewPlayerReductionPoints(_player);
					}
				}
			}
			else if (spriteInventory.getGlobalBounds().contains(worldPos) && isInventoryShown)
			{
				sf::FloatRect floatRect = spriteInventory.getGlobalBounds();

				for (int row = 0; row < ROW_INVENTORY; row++)
				{
					for (int col = 0; col < COL_INVENTORY; col++)
					{
						sf::IntRect rect = sf::IntRect({ int(floatRect.position.x + col * CELL_WIDTH_INVENTORY), int(floatRect.position.y + row * CELL_HEIGHT_INVENTORY) }, { int(CELL_WIDTH_INVENTORY), int(CELL_HEIGHT_INVENTORY) });
						if (rect.contains(sf::Vector2i(worldPos)))
						{
							int index = col + row * COL_INVENTORY;
							if ((m_Inventory.find(index) != m_Inventory.end()))
							{
								std::cout << "taken at index invetory " << index << std::endl;
								equipmentTaken = m_Inventory.at(index);
								m_Inventory.erase(index);
								isEquipementTaken = true;
							}
						}
					}
				}
			}
		}
	}

	if (isInventoryShown)
	{
		sf::FloatRect scrollRect = sf::FloatRect({ spriteScroll.getGlobalBounds().position.x, float(scrollHeigthMin) }, { spriteScroll.getGlobalBounds().size.x, float(scrollHeigthMax - scrollHeigthMin) });
		if (scrollRect.contains(worldPos))
		{
			if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
			{

				if (worldPos.y > scrollHeigthMax)
				{
					spriteScroll.setPosition(sf::Vector2f(spriteScroll.getPosition().x, float(scrollHeigthMax)));
				}
				else if (worldPos.y < scrollHeigthMin)
				{
					spriteScroll.setPosition(sf::Vector2f(spriteScroll.getPosition().x, float(scrollHeigthMin)));
				}
				else
				{
					spriteScroll.setPosition(sf::Vector2f(spriteScroll.getPosition().x, worldPos.y));
				}
			}

			spriteInventory.setOrigin(sf::Vector2f(float(spriteInventory.getOrigin().x), float(-(spriteInventory.getPosition().y - spriteScroll.getPosition().y))));
		}
	}
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
	{
		isMousePressed = true;
	}
	else
	{
		isMousePressed = false;
	}

	if (timerNewItem > 0)
	{
		timerNewItem -= _dt;
	}
}

int InventoryManager::GetCellIndexAtPosition(sf::Vector2f _position)
{
	for (int row = 0; row < MAX_ROW; row++)
	{
		for (int col = 0; col < MAX_COL; col++)
		{
			InventoryCase& cell = caseArray[row][col];
			sf::IntRect rect = sf::IntRect({ int(cell.position.x),int(cell.position.y) }, { (int)CELL_WIDTH * cell.size - 2, (int)CELL_HEIGHT_WITH_OFFSET });
			if (rect.contains(sf::Vector2i(_position)))
			{
				return col + row * MAX_COL;
			}
		}
	}
	return -1;
}

std::string InventoryManager::EquipementDataToString(Equipment* _equipement, bool isSizeNeeded)
{
	std::string tempString;

	switch (_equipement->GetName())
	{
	case SWORD:
		tempString += "Sword\n";
		break;
	case SCIMITAR:
		tempString += "Scimitar\n";
		break;
	case DAGGER:
		tempString += "Dagger\n";
		break;
	case SPEAR:
		tempString += "Spear\n";
		break;
	case AXE:
		tempString += "Axe\n";
		break;
	case MULTISPELL:
		tempString += "Multispell\n";
		break;
	case MONOSPELL:
		tempString += "Monospell\n";
		break;
	case HELMET:
		tempString += "Helmet\n";
		break;
	case CHESTPLATE:
		tempString += "Chestplate\n";
		break;
	case SHIELD:
		tempString += "Shield\n";
		break;
	case SPIKE_SHIELD:
		tempString += "Spike Shield\n";
		break;
	default:
		break;
	}

	if (isSizeNeeded)
	{
		tempString += "Size " + std::to_string(_equipement->GetCaseSize()) + "\n";
	}
	if (_equipement->GetMainDamage() > 0 || _equipement->GetSecondDamage() > 0)
	{
		if (_equipement->GetMainDamage() > 999)
		{
			tempString += "Damage 1k\n";
		}
		else
		{
			tempString += "Damage " + std::to_string(_equipement->GetMainDamage()) + "\n";
		}
		if (_equipement->GetSecondDamage() > 0)
		{
			tempString += "SubDam " + std::to_string(_equipement->GetSecondDamage()) + "\n";
		}

	}
	if (_equipement->GetBlockPoint() > 0)
	{
		tempString += "Block " + std::to_string(_equipement->GetBlockPoint()) + "\n";
	}
	if (_equipement->GetBonusHP() > 0)
	{
		tempString += "HP " + std::to_string(_equipement->GetBonusHP()) + "\n";
	}
	if (_equipement->GetCounterDamage() > 0)
	{
		tempString += "Counter " + std::to_string(_equipement->GetCounterDamage()) + "\n";
	}

	return tempString;
}

bool InventoryManager::SetEquipmentToInventory(Equipment* _equipment, int _index)
{
	if (_index < 0 || _index >= ROW_INVENTORY * COL_INVENTORY)
	{
		return false;
	}
	if ((m_Inventory.find(_index) == m_Inventory.end()))
	{
		m_Inventory.emplace(_index, _equipment);
		return true;
	}
	return false;
}

int InventoryManager::GetInventoryIndexAtPosition(sf::Vector2f _position)
{
	sf::FloatRect floatRect = spriteInventory.getGlobalBounds();

	for (int row = 0; row < ROW_INVENTORY; row++)
	{
		for (int col = 0; col < COL_INVENTORY; col++)
		{
			sf::IntRect rect = sf::IntRect({ int(floatRect.position.x + col * CELL_WIDTH_INVENTORY), int(floatRect.position.y + row * CELL_HEIGHT_INVENTORY) }, { int(CELL_WIDTH_INVENTORY), int(CELL_HEIGHT_INVENTORY) });
			if (rect.contains(sf::Vector2i(_position)))
			{
				//std::cout << "cell index " << col + row * COL_INVENTORY << std::endl;
				return col + row * COL_INVENTORY;
			}
		}
	}
	return -1;
}

int InventoryManager::GetFirstInventoryFree()
{
	for (size_t i = 0; i < ROW_INVENTORY * COL_INVENTORY; i++)
	{
		if ((m_Inventory.find(i) == m_Inventory.end()))
		{
			return i;
		}
	}
	return -1;
}

void InventoryManager::SetNewPlayerMaxHP(Player* _player)
{
	int tempMaxHP = 100;

	for (int row = 0; row < MAX_ROW; row++)
	{
		for (int col = 0; col < MAX_COL; col++)
		{
			InventoryCase& cell = caseArray[row][col];
			if (!cell.hasEquipment)
			{
				continue;
			}

			if (cell.equipment->GetBonusHP() > 0)
			{
				tempMaxHP += cell.equipment->GetBonusHP();
			}
		}
	}

	std::cout << "HP MAX : " << tempMaxHP << std::endl;
	std::cout << "HP : " << _player->GetHP() << std::endl;

	_player->maxHP = tempMaxHP;
	if (!_player->IsInMarket() && !_player->IsInBlackSmith())
	{
		if (_player->GetHP() > tempMaxHP)
		{
			_player->SetHP(tempMaxHP);
		}
	}
	else
	{
		if (_player->GetHP() < tempMaxHP)
		{
			_player->SetHP(tempMaxHP);
		}
	}
}

void InventoryManager::SetNewPlayerDamage(Player* _player)
{
	float tempDamage = 0.f;

	for (int row = 0; row < MAX_ROW; row++)
	{
		for (int col = 0; col < MAX_COL; col++)
		{
			InventoryCase& cell = caseArray[row][col];
			if (!cell.hasEquipment)
			{
				continue;
			}

			if (cell.equipment->GetMainDamage() > 0.f)
			{
				tempDamage += cell.equipment->GetMainDamage();
			}
			if (cell.equipment->GetSecondDamage() > 0.f)
			{
				tempDamage += (cell.equipment->GetSecondDamage() / 3.f);
			}
		}
	}
	_player->SetDamage((int)(tempDamage / 6));
}

void InventoryManager::SetNewPlayerReductionPoints(Player* _player)
{
	float tempReduction = 0.f;

	for (int row = 0; row < MAX_ROW; row++)
	{
		for (int col = 0; col < MAX_COL; col++)
		{
			InventoryCase& cell = caseArray[row][col];
			if (!cell.hasEquipment)
			{
				continue;
			}

			if (cell.equipment->GetBlockPoint() > 0.f)
			{
				tempReduction += cell.equipment->GetBlockPoint();
			}
		}
	}
	_player->SetBlockPoint((int)(tempReduction/6));
}

void InventoryManager::SetTextureFromRarityEquiped(EquipmentRarity _rarity)
{
	switch (_rarity)
	{
	case COMMON_RARITY:
		spriteContainer.setTexture(textureContainer0);
		break;
	case UNCOMMON_RARITY:
		spriteContainer.setTexture(textureContainer1);
		break;
	case RARE_RARITY:
		spriteContainer.setTexture(textureContainer2);
		break;
	case EPIC_RARITY:
		spriteContainer.setTexture(textureContainer3);
		break;
	case LEGENDARY_RARITY:
		spriteContainer.setTexture(textureContainer4);
		break;
	default:
		break;
	}
}

void InventoryManager::SetTextureFromRarityInventory(EquipmentRarity _rarity)
{
	switch (_rarity)
	{
	case COMMON_RARITY:
		spriteContainerInventory.setTexture(textureContainerInventory0);
		break;
	case UNCOMMON_RARITY:
		spriteContainerInventory.setTexture(textureContainerInventory1);
		break;
	case RARE_RARITY:
		spriteContainerInventory.setTexture(textureContainerInventory2);
		break;
	case EPIC_RARITY:
		spriteContainerInventory.setTexture(textureContainerInventory3);
		break;
	case LEGENDARY_RARITY:
		spriteContainerInventory.setTexture(textureContainerInventory4);
		break;
	default:
		break;
	}
}

void InventoryManager::SetTextureForEquipement(EquipmentName _name)
{
	switch (_name)
	{
	case SWORD:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 3 , 7 }, { 22 , 23 }));
		break;
	case SCIMITAR:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 57 , 7 }, { 20 , 23 }));
		break;
	case DAGGER:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 83 , 7 }, { 16 , 23 }));
		break;
	case SPEAR:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 73 , 46 }, { 22 , 21 }));
		break;
	case AXE:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 14 , 49 }, { 23 , 23 }));
		break;
	case MULTISPELL:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 28 , 7 }, { 25 , 27 }));
		break;
	case MONOSPELL:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 28 , 7 }, { 25 , 27 }));
		break;
	case HELMET:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 148 , 0 }, { 18 , 19 }));
		break;
	case CHESTPLATE:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 130 , 0 }, { 17 , 17 }));
		break;
	case SHIELD:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 112 , 0 }, { 18 , 18 }));
		break;
	case SPIKE_SHIELD:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 169 , 0 }, { 18 , 20 }));
		break;
	default:
		break;
	}
}

void InventoryManager::SendToInventory(Equipment* _equipment)
{
	SetEquipmentToInventory(_equipment, GetFirstInventoryFree());
}

bool InventoryManager::IsEquipementInHand()
{
	return isEquipementTaken;
}

void InventoryManager::SetIsEquipementInHand(bool _state)
{
	isEquipementTaken = _state;
}

Equipment* InventoryManager::GetEquipementInHand()
{
	return equipmentTaken;
}

void InventoryManager::SetEquipementInHand(Equipment* _equipment)
{
	equipmentTaken = _equipment;
}

void InventoryManager::ChangeStateShownInventory()
{
	if (isInventoryShown)
	{
		isInventoryShown = false;
		std::cout << "false" << std::endl;
	}
	else
	{
		isInventoryShown = true;
		spriteScroll.setPosition(sf::Vector2f(spriteScroll.getPosition().x, float(scrollHeigthMin)));
		std::cout << "true" << std::endl;
	}
}

std::vector<Equipment*> InventoryManager::EquipmentAtCol(int _col)
{
	std::vector<Equipment*> vectorEquipement;

	int col = _col - 1;
	if (col < 0 || col >= MAX_COL)
	{
		return vectorEquipement;
	}

	for (int row = 0; row < MAX_ROW; row++)
	{
		InventoryCase& cell = caseArray[row][col];

		if (cell.isUsed && cell.mainCaseAddress != nullptr)
		{
			vectorEquipement.push_back(cell.mainCaseAddress->equipment);
		}
	}

	return vectorEquipement;
}

Equipment* InventoryManager::GetEquipedEquipementAtIndex(int _index, bool unequip)
{
	for (int row = 0; row < MAX_ROW; row++)
	{
		for (int col = 0; col < MAX_COL; col++)
		{
			InventoryCase& cell = caseArray[row][col];
			if (!cell.hasEquipment)
			{
				continue;
			}

			if (cell.index == _index)
			{
				if (unequip)
				{
					Equipment* tempEquipment = cell.equipment;
					UnequipEquipment(cell.index);
					return tempEquipment;
				}
				else
				{
					return cell.equipment;
				}
			}
		}
	}

	return nullptr;
}

int InventoryManager::GetRandomEquipedEquipementIndex()
{
	int quantityEquipedEquipment = 0;

	for (int row = 0; row < MAX_ROW; row++)
	{
		for (int col = 0; col < MAX_COL; col++)
		{
			InventoryCase& cell = caseArray[row][col];
			if (!cell.hasEquipment)
			{
				continue;
			}
			quantityEquipedEquipment++;
		}
	}

	std::cout << "number of equipement equiped " << quantityEquipedEquipment << std::endl;

	int randomVal;

	if (quantityEquipedEquipment > 0)
	{
		randomVal = rand() % quantityEquipedEquipment;
	}
	else
	{
		randomVal = 1;
	}


	int val = 0;

	for (int row = 0; row < MAX_ROW; row++)
	{
		for (int col = 0; col < MAX_COL; col++)
		{
			InventoryCase& cell = caseArray[row][col];
			if (!cell.hasEquipment)
			{
				continue;
			}

			if (randomVal == val)
			{
				return cell.index;
			}

			val++;
		}
	}

	return -1;
}

void InventoryManager::SetRandomEquipementFromLootable(LootableEquipmentManager& _lootableEquipement, Player& _player)
{
	Equipment* randomEquipment = new Equipment(_lootableEquipement.LootableEquipmentManager::LootRandomEquipment());

	int val = rand() % 100;

	switch (_player.GetSemiTurnCount())
	{
	case 0:
		randomEquipment->GetRarityValues(COMMON_RARITY);
		break;
	case 1:
		if (val < 60)
		{
			randomEquipment->GetRarityValues(COMMON_RARITY);
		}
		else
		{
			randomEquipment->GetRarityValues(UNCOMMON_RARITY);
		}
		break;
	case 2:
		if (val < 20)
		{
			randomEquipment->GetRarityValues(COMMON_RARITY);
		}
		else if (val >= 90)
		{
			randomEquipment->GetRarityValues(RARE_RARITY);
		}
		else
		{
			randomEquipment->GetRarityValues(UNCOMMON_RARITY);
		}
		break;
	case 3:
		if (val < 85)
		{
			randomEquipment->GetRarityValues(UNCOMMON_RARITY);
		}
		else
		{
			randomEquipment->GetRarityValues(RARE_RARITY);
		}
		break;
	case 4:
		if (val < 75)
		{
			randomEquipment->GetRarityValues(UNCOMMON_RARITY);
		}
		else
		{
			randomEquipment->GetRarityValues(RARE_RARITY);
		}
		break;
	case 5:
		if (val < 40)
		{
			randomEquipment->GetRarityValues(UNCOMMON_RARITY);
		}
		else if (val >= 90)
		{
			randomEquipment->GetRarityValues(EPIC_RARITY);
		}
		else
		{
			randomEquipment->GetRarityValues(RARE_RARITY);
		}
		break;
	case 6:
		if (val < 80)
		{
			randomEquipment->GetRarityValues(RARE_RARITY);
		}
		else
		{
			randomEquipment->GetRarityValues(EPIC_RARITY);
		}
		break;
	case 7:
		if (val < 60)
		{
			randomEquipment->GetRarityValues(RARE_RARITY);
		}
		else
		{
			randomEquipment->GetRarityValues(EPIC_RARITY);
		}
		break;
	default:
		randomEquipment->GetRarityValues(LEGENDARY_RARITY);
		break;
	}

	SendToInventory(randomEquipment);
	timerNewItem = 2.f;
	newEquipement = randomEquipment;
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