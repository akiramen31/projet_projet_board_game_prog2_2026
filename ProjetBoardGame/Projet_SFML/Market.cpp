// Biggest part made by : Akira
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//
//Made by Akira

#include "Market.hpp"

MarketPlace::MarketPlace() : spriteBG(textureBG), spriteEquipement(textureEquipments), text(font)
{
	if (!textureBG.loadFromFile("Assets/Market.png"))
	{
		std::cout << "Error loading background texture" << std::endl;
	}
	if (!textureEquipments.loadFromFile("Assets/Equipments.png"))
	{
		std::cout << "Impossible de charger Equipments.png" << std::endl;
		return;
	}

	spriteBG.setTexture(textureBG, true);

	spriteBG.setOrigin(sf::Vector2f(spriteBG.getLocalBounds().getCenter()));

	sf::Vector2f position(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 2.5f);

	spriteBG.setPosition(position);

	if (!font.openFromFile(FONT))
	{
		std::cout << "Impossible de charger " << FONT << std::endl;
		return;
	}

	text.setFont(font);
	text.setCharacterSize(50);
	text.setScale(sf::Vector2f(0.25, 0.25));
	text.setOutlineColor(sf::Color::Black);
	text.setOutlineThickness(5.f);

	rectEquipement[0].size = sf::Vector2f(60, 66);
	rectEquipement[1].size = sf::Vector2f(60, 66);
	rectEquipement[2].size = sf::Vector2f(60, 66);

	rectEquipement[0].position = sf::Vector2f(position.x - 71, position.y - 92);
	rectEquipement[1].position = sf::Vector2f(position.x + 30, position.y - 106);
	rectEquipement[2].position = sf::Vector2f(position.x + 159, position.y - 135);

	rectSell.size = sf::Vector2f(80, 20);
	rectSell.position = sf::Vector2f(position.x - 191, position.y - 19);

	rectBlessing.size = sf::Vector2f(56, 46);
	rectBlessing.position = sf::Vector2f(position.x - 185, position.y - 95);
}

void MarketPlace::EnterMarket(LootableEquipmentManager& _lootableEquipement, InventoryManager* _inventory, Player& _player)
{
	std::cout << "Enter Market" << std::endl;

	for (size_t i = 0; i < 3; i++)
	{
		if (m_equipment.find(i) == m_equipment.end())
		{
			Equipment* randomEquipment = new Equipment(_lootableEquipement.LootableEquipmentManager::LootRandomEquipment());
			randomEquipment->GetRarityValues(COMMON_RARITY);
			m_equipment.emplace(i, randomEquipment);
			isEquipmentInCell[i] = true;

			textEquipment[i] = EquipementDataToString(randomEquipment);
		}
	}

	if (IsPlayerAbleToBuyRow(_inventory, _player))
	{
		blessing = BLESSING_ADD_LINE;
		textBlessing = "Get a new row of equiped\n";
		textBlessing += "at the cost of 1000";
		costBlessing = 1000;
	}
	else
	{
		int val = rand() % 3;

		if (_player.GetDiceAmount() >= 2)
		{
			val = 0;
		}

		switch (val)
		if (_player.GetDiceAmount() == 1)
		{
			switch (rand() % 3)
			{
			case 0:
				blessing = BLESSING_COIN;
				textBlessing = "Get 2500 coins\n";
				textBlessing += "at the cost of 1500";
				costBlessing = 1500;
				break;
			case 1:

				blessing = BLESSING_ADD_DICE;
				textBlessing = "Get a new dice\n";
				textBlessing += "at the cost of 1500";
				costBlessing = 1500;
				break;
			case 2:
				blessing = BLESSING_UPGRADE_ITEM;
				textBlessing = "Upgrade a random equipment\n";
				textBlessing += "at the cost of 1750";
				costBlessing = 1750;
				break;
			default:
				break;
			}
		}
		else
		{
			switch (rand() % 2)
			{
			case 0:
				blessing = BLESSING_COIN;
				textBlessing = "Get 2500 coins\n";
				textBlessing += "at the cost of 1500";
				costBlessing = 1500;
				break;
			case 1:
				blessing = BLESSING_UPGRADE_ITEM;
				textBlessing = "Upgrade a random equipment\n";
				textBlessing += "at the cost of 1750";
				costBlessing = 1750;
				break;
			default:
				break;
			}
		}
	}
	isBlessingBought = false;
}

void MarketPlace::ExitMarket(LootableEquipmentManager& _lootableEquipement, Player& _player, CombatScene& _combatScene)
{
	std::cout << "Exit Market" << std::endl;

	for (size_t i = 0; i < 3; i++)
	{
		if (isEquipmentInCell[i])
		{
			if ((m_equipment.find(i) != m_equipment.end()))
			{
				//std::cout << "Exit Market " << i << std::endl;
				DroppableEquipment droppableEquipment;
				droppableEquipment.equipmentName = m_equipment.at(i)->GetName();
				droppableEquipment.size = m_equipment.at(i)->GetCaseSize();
				droppableEquipment.equipmentRarity = COMMON_RARITY;
				_lootableEquipement.ReplaceEquipmentInLootTable(droppableEquipment);
				isEquipmentInCell[i] = false;
			}
		}
	}
	m_equipment.clear();
	_player.FullHealPlayer();
	_combatScene.LaunchBattle(_player);

}

void MarketPlace::Update(sf::RenderWindow& _window, LootableEquipmentManager& _lootableEquipement, InventoryManager* _inventory, Player& _player, float _dt)
{
	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);
	//std::cout << "pos in word " << worldPos.x << " " << worldPos.y << std::endl;

	for (size_t i = 0; i < 3; i++)
	{
		if (rectEquipement[i].contains(worldPos))
		{
			//std::cout << "mouse in " << i << std::endl;
			if (isEquipmentInCell[i])
			{
				if (m_equipment.find(i) != m_equipment.end())
				{
					if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && !isMousePressed)
					{
						//std::cout << "player click equipement " << i << std::endl;
						DroppableEquipment droppableEquipment;
						droppableEquipment.equipmentName = m_equipment.at(i)->GetName();
						droppableEquipment.size = m_equipment.at(i)->GetCaseSize();
						droppableEquipment.equipmentRarity = m_equipment.at(i)->GetRarity();

						if (_player.GetCoins() >= m_equipment.at(i)->equipmentDataManager->GetEquipmentInfo(droppableEquipment, COST))
						{
							std::cout << "player bought equipement " << i << std::endl;
							_player.LooseCoins(m_equipment.at(i)->equipmentDataManager->GetEquipmentInfo(droppableEquipment, COST));
							_inventory->SendToInventory(m_equipment.at(i));
							isEquipmentInCell[i] = false;
						}
					}
				}
			}
		}
	}

	if (!isBlessingBought)
	{
		if (rectBlessing.contains(worldPos))
		{
			//std::cout << "mouse in blessing" << std::endl;
			if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && !isMousePressed)
			{
				if (_player.GetCoins() >= costBlessing)
				{
					isBlessingBought = true;

					switch (blessing)
					{
					case BLESSING_COIN:
						_player.AddCoins(2500);
						break;
					case BLESSING_ADD_DICE:
						_player.SetDiceAmount(_player.GetDiceAmount() + 1);
						break;
					case BLESSING_UPGRADE_ITEM:
					{
						int index = _inventory->GetRandomEquipedEquipementIndex();

						if (index > 0)
						{
							Equipment* tempEquipment = _inventory->GetEquipedEquipementAtIndex(index);
							tempEquipment->GetRarityValues(LEGENDARY_RARITY);
							_inventory->SetEquipmentToCase(tempEquipment, index);
						}
					}
					break;
					case BLESSING_ADD_LINE:
						if (!_inventory->GetIsSecondRowUnlocked())
						{
							_inventory->SetSecondRowUnlocked(true);
						}
						else if (!_inventory->GetIsThirdRowUnlocked())
						{
							_inventory->SetThirdRowUnlocked(true);
						}
						break;
						//default:
						//	break;
					}
					_player.LooseCoins(costBlessing);
				}
			}
		}
	}


	if (rectSell.contains(worldPos))
	{
		//std::cout << "mouse in sell" << std::endl;
		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && !isMousePressed)
		{
			if (_inventory->IsEquipementInHand())
			{
				_inventory->SetIsEquipementInHand(false);
				Equipment* tempEquipement = _inventory->GetEquipementInHand();

				DroppableEquipment droppableEquipment;
				droppableEquipment.equipmentName = tempEquipement->GetName();
				droppableEquipment.size = tempEquipement->GetCaseSize();
				droppableEquipment.equipmentRarity = tempEquipement->GetRarity();
				_lootableEquipement.ReplaceEquipmentInLootTable(droppableEquipment);

				int coin = tempEquipement->equipmentDataManager->GetEquipmentInfo(droppableEquipment, COST);
				coin *= 0.8f;
				_player.AddCoins(coin);
			}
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
}

void MarketPlace::Draw(sf::RenderWindow& _window)
{
	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);

	_window.draw(spriteBG);

	for (size_t i = 0; i < 3; i++)
	{
		if (isEquipmentInCell[i])
		{
			if ((m_equipment.find(i) != m_equipment.end()))
			{
				SetTextureForEquipement(m_equipment.at(i)->GetName());
				spriteEquipement.setPosition(sf::Vector2f(rectEquipement[i].getCenter()));

				sf::FloatRect rectEquipment = spriteEquipement.getGlobalBounds();
				spriteEquipement.setOrigin(sf::Vector2f(floor(rectEquipment.size.x / 2), floor(rectEquipment.size.y / 2)));

				if (rectEquipement[i].contains(worldPos))
				{
					text.setFillColor(sf::Color::White);
					text.setString(textEquipment[i]);
					text.setPosition(sf::Vector2f(float(worldPos.x), float(worldPos.y)));
					text.setOrigin(sf::Vector2f(float(text.getLocalBounds().size.x / 2), 0));
				}
			}
		}

		_window.draw(spriteEquipement);

		if (text.getString() != "")
		{
			_window.draw(text);
		}

		spriteEquipement.setTextureRect(sf::IntRect({ 0, 0 }, { 0 , 0 }));
		text.setString("");
	}


	if (!isBlessingBought)
	{
		text.setFillColor(sf::Color::White);
		text.setString(textBlessing);
		text.setPosition(rectBlessing.getCenter());
		text.setOrigin(sf::Vector2f(float(text.getLocalBounds().size.x / 2), float(text.getLocalBounds().size.y / 2)));
		_window.draw(text);
	}

	text.setPosition(rectSell.getCenter());
	text.setString("SELL");
	text.setOrigin(sf::Vector2f(float(text.getLocalBounds().size.x / 2), float(text.getLocalBounds().size.y / 2)));
	text.setFillColor(sf::Color::Yellow);
	_window.draw(text);

	spriteEquipement.setTextureRect(sf::IntRect({ 0, 0 }, { 0 , 0 }));
	text.setString("");
}

std::string MarketPlace::EquipementDataToString(Equipment* _equipement)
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

	if (_equipement->GetMainDamage() > 0 || _equipement->GetSecondDamage() > 0)
	{
		tempString += "Damage " + std::to_string(_equipement->GetMainDamage()) + "\n";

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

	DroppableEquipment droppableEquipment;
	droppableEquipment.equipmentName = _equipement->GetName();
	droppableEquipment.size = _equipement->GetCaseSize();
	droppableEquipment.equipmentRarity = _equipement->GetRarity();

	tempString += "Cost " + std::to_string(_equipement->equipmentDataManager->GetEquipmentInfo(droppableEquipment, COST));

	return tempString;
}

void MarketPlace::SetTextureForEquipement(EquipmentName _name)
{
	switch (_name)
	{
	case SWORD:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 1 , 8 }, { 24 , 24 }));
		break;
	case SCIMITAR:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 57 , 7 }, { 20 , 23 }));
		break;
	case DAGGER:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 83 , 8 }, { 16 , 22 }));
		break;
	case SPEAR:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 44 , 46 }, { 51 , 50 }));
		break;
	case AXE:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 3 , 49 }, { 34 , 30 }));
		break;
	case MULTISPELL:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 28 , 3 }, { 25 , 31 }));
		break;
	case MONOSPELL:
		spriteEquipement.setTexture(textureEquipments);
		spriteEquipement.setTextureRect(sf::IntRect({ 28 , 3 }, { 25 , 31 }));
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

bool MarketPlace::IsPlayerAbleToBuyRow(InventoryManager* _inventory, Player& _player)
{
	if (_player.GetSemiTurnCount() >= 2 && !_inventory->GetIsSecondRowUnlocked())
	{
		return true;
	}

	if (_player.GetSemiTurnCount() > 6 && !_inventory->GetIsThirdRowUnlocked() && _inventory->GetIsSecondRowUnlocked())
	{
		return true;
	}

	return false;
}
