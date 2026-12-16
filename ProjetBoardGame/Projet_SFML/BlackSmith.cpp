// Biggest part made by : Loris
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//
//Made by Loris

#include "BlackSmith.hpp"

BlackSmith::BlackSmith() : spriteBlackSmithBackground(textureBlackSmithBackGround), spriteEquipmentSlotBeforeUpgrade(textureEquipmentSlot),
spriteEquipmentSlotAfterUpgrade(textureEquipmentSlot), spriteCostContainer(textureCostContainer), spriteUpgradeButton(textureUpgradeButton),
spriteEquipement(textureEquipments), equipment(nullptr), buyUpgradeBuffer("Assets/Sound and Music/Alice_coins_gather_medium.ogg"), buyUpgradeSound(buyUpgradeBuffer),
legendaryBuffer("Assets/Sound and Music/legendaryForgeSound.ogg"), legendarySound(legendaryBuffer)
{
	if (!textureBlackSmithBackGround.loadFromFile("Assets/BlackSmith/BlackSmith.png"))
	{
		std::cout << "Error loading background texture" << std::endl;
	}
	if (!textureEquipmentSlot.loadFromFile("Assets/BlackSmith/Forge_Item_Container.png"))
	{
		std::cout << "Error loading equipmentSlot texture" << std::endl;
	}
	if (!textureCostContainer.loadFromFile("Assets/BlackSmith/Forge_Arrow_Upgrade.png"))
	{
		std::cout << "Error loading cost container texture" << std::endl;
	}
	if (!textureUpgradeButton.loadFromFile("Assets/BlackSmith/Forge_Button_Upgrade.png"))
	{
		std::cout << "Error loading upgrade button texture" << std::endl;
	}
	if (!textureEquipments.loadFromFile("Assets/Equipments.png"))
	{
		std::cout << "Impossible de charger Equipments.png" << std::endl;
		return;
	}

	spriteBlackSmithBackground.setTexture(textureBlackSmithBackGround, true);
	spriteEquipmentSlotBeforeUpgrade.setTexture(textureEquipmentSlot, true);
	spriteEquipmentSlotAfterUpgrade.setTexture(textureEquipmentSlot, true);
	spriteCostContainer.setTexture(textureCostContainer, true);
	spriteUpgradeButton.setTexture(textureUpgradeButton, true);
	spriteEquipement.setTexture(textureEquipments, true);

	spriteBlackSmithBackground.setOrigin(sf::Vector2f(textureBlackSmithBackGround.getSize().x / 2.f, textureBlackSmithBackGround.getSize().y / 2.f));
	spriteEquipmentSlotBeforeUpgrade.setOrigin(sf::Vector2f(textureEquipmentSlot.getSize().x / 2.f, textureEquipmentSlot.getSize().y / 2.f));
	spriteEquipmentSlotAfterUpgrade.setOrigin(sf::Vector2f(textureEquipmentSlot.getSize().x / 2.f, textureEquipmentSlot.getSize().y / 2.f));
	spriteCostContainer.setOrigin(sf::Vector2f(textureCostContainer.getSize().x / 2.f, textureCostContainer.getSize().y / 2.f / 4.f));
	spriteUpgradeButton.setOrigin(sf::Vector2f(textureUpgradeButton.getSize().x / 2.f, textureUpgradeButton.getSize().y / 2.f / 4.f));

	sf::Vector2f upgradeButtonPos(45.f, 60.f);
	sf::Vector2f equipmentBeforeUpgradePos(-165.f, -70.f);
	sf::Vector2f equipmentAfterUpgradePos(45, -70.f);
	sf::Vector2f costContainerPos(-60, -70);

	sf::Vector2f position(float(SCREEN_WIDTH * 0.5f), float(SCREEN_HEIGHT * 1.5f));

	spriteBlackSmithBackground.setPosition(position);
	spriteEquipmentSlotBeforeUpgrade.setPosition(position + equipmentBeforeUpgradePos);
	spriteEquipmentSlotAfterUpgrade.setPosition(position + equipmentAfterUpgradePos);
	spriteCostContainer.setPosition(position + costContainerPos);
	spriteUpgradeButton.setPosition(position + upgradeButtonPos);

	if (!font.openFromFile(FONT))
	{
		std::cout << "Impossible de charger " << FONT << std::endl;
		return;
	}

	legendarySound.setVolume(300.f);
}

void BlackSmith::UpdateBlackSmith(sf::RenderWindow& _window, float _dt, InventoryManager* _inventory, Player& _player)
{
	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);

	if (!isEquipmentInForge)
	{

		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && !isMousePressed)
		{
			if (spriteEquipmentSlotBeforeUpgrade.getGlobalBounds().contains(worldPos))
			{
				if (_inventory->IsEquipementInHand())
				{
					equipment = _inventory->GetEquipementInHand();
					isEquipmentInForge = true;

					if (equipment->GetRarity() != LEGENDARY_RARITY)
					{
						equipmentBeforeUpgrade = EquipementDataToString(equipment);
						equipment->GetRarityValues();
						equipmentAfterUpgrade = EquipementDataToString(equipment);
						equipment->GetRarityValues(GetPrecendentRarity(equipment->GetRarity()));
					}
					else
					{
						equipmentBeforeUpgrade = EquipementDataToString(equipment);
						equipmentAfterUpgrade = EquipementDataToString(equipment);
					}

					switch (equipment->GetRarity())
					{
					case COMMON_RARITY:
						goldCost = UNCOMMON_VALUE;
						break;
					case UNCOMMON_RARITY:
						goldCost = RARE_VALUE;
						break;
					case RARE_RARITY:
						goldCost = EPIC_VALUE;
						break;
					case EPIC_RARITY:
						goldCost = LEGENDARY_VALUE;
						break;
					default:
						goldCost = 0;
						break;
					}
					playerCoin = _player.GetCoins();
					stringGoldCost = to_string(goldCost);
					stringGoldCost += " Coins";
					_inventory->SetIsEquipementInHand(false);
				}
			}
		}
	}
	else
	{
		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && !isMousePressed)
		{
			if (spriteEquipmentSlotBeforeUpgrade.getGlobalBounds().contains(worldPos) && !_inventory->IsEquipementInHand())
			{
				_inventory->SetEquipementInHand(equipment);
				_inventory->SetIsEquipementInHand(true);
				isEquipmentInForge = false;
			}
			else if (spriteUpgradeButton.getGlobalBounds().contains(worldPos))
			{
				if (playerCoin >= goldCost && goldCost != 0)
				{
					if (equipment->GetRarity() == EPIC_RARITY)
					{
						legendarySound.play();
					}
					else
					{
						buyUpgradeSound.play();
					}


					equipment->GetRarityValues();
					_inventory->SetEquipementInHand(equipment);
					_inventory->SetIsEquipementInHand(true);
					isEquipmentInForge = false;
					_player.LooseCoins(goldCost); // need to be tested
				}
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

	if (spriteUpgradeButton.getGlobalBounds().contains(worldPos))
	{
		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
		{
			spriteUpgradeButton.setTextureRect(sf::IntRect({ 0, 29 * 2 }, { 76, 29 }));
		}
		else
		{
			spriteUpgradeButton.setTextureRect(sf::IntRect({ 0, 29 }, { 76, 29 }));
		}
	}
	else
	{
		spriteUpgradeButton.setTextureRect(sf::IntRect({ 0, 0 }, { 76, 29 }));
	}

	if (!isEquipmentInForge)
	{
		spriteCostContainer.setTextureRect(sf::IntRect({ 0, 0 }, { 64, 40 }));
	}
	else
	{
		if (playerCoin >= goldCost && goldCost != 0)
		{
			spriteCostContainer.setTextureRect(sf::IntRect({ 0, 80 }, { 64, 40 }));
		}
		else
		{
			spriteCostContainer.setTextureRect(sf::IntRect({ 0, 40 }, { 64, 40 }));
		}
	}
}

BlackSmith::~BlackSmith()
{

}

void BlackSmith::DrawBlackSmith(sf::RenderWindow& _window)
{
	_window.draw(spriteBlackSmithBackground);
	_window.draw(spriteEquipmentSlotBeforeUpgrade);
	_window.draw(spriteEquipmentSlotAfterUpgrade);
	_window.draw(spriteCostContainer);
	_window.draw(spriteUpgradeButton);


	if (isEquipmentInForge)
	{
		sf::Text text(font);
		text.setCharacterSize(50);
		text.setScale(sf::Vector2f(0.25, 0.25));

		SetTextureForEquipement(equipment->GetName());

		sf::FloatRect rectEquipment = spriteEquipement.getGlobalBounds();
		sf::FloatRect rect = spriteEquipmentSlotBeforeUpgrade.getGlobalBounds();

		text.setString(equipmentBeforeUpgrade);
		text.setPosition(sf::Vector2f(rect.getCenter().x, (rect.getCenter().y + (rect.size.y / 4))));
		text.setOrigin(sf::Vector2f((text.getLocalBounds().size.x / 2), (text.getLocalBounds().size.y / 2)));
		text.setOutlineColor(sf::Color::Black);
		text.setOutlineThickness(5.f);
		_window.draw(text);

		spriteEquipement.setOrigin(sf::Vector2f(floor(rectEquipment.size.x / 2), floor(rectEquipment.size.y / 2)));
		spriteEquipement.setPosition(sf::Vector2f(rect.getCenter().x, (rect.getCenter().y - (rect.size.y / 4))));
		_window.draw(spriteEquipement);

		rect = spriteEquipmentSlotAfterUpgrade.getGlobalBounds();

		text.setString(equipmentAfterUpgrade);
		text.setPosition(sf::Vector2f(rect.getCenter().x, (rect.getCenter().y + (rect.size.y / 4))));
		text.setOrigin(sf::Vector2f((text.getLocalBounds().size.x / 2), (text.getLocalBounds().size.y / 2)));
		_window.draw(text);

		spriteEquipement.setPosition(sf::Vector2f(rect.getCenter().x, (rect.getCenter().y - (rect.size.y / 4))));
		_window.draw(spriteEquipement);

		text.setString(stringGoldCost);
		text.setPosition(spriteCostContainer.getGlobalBounds().getCenter() + sf::Vector2f(0.f, 30.f));
		text.setOrigin(sf::Vector2f((text.getLocalBounds().size.x / 2), (text.getLocalBounds().size.y / 1)));

		_window.draw(text);
	}
}

void BlackSmith::ExitBlackSmith(InventoryManager* _inventory)
{
	if (isEquipmentInForge)
	{
		isEquipmentInForge = false;
		_inventory->SendToInventory(equipment);
	}
}

std::string BlackSmith::EquipementDataToString(Equipment* _equipement)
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

	return tempString;
}

EquipmentRarity BlackSmith::GetPrecendentRarity(EquipmentRarity _rarity)
{
	switch (_rarity)
	{
	case UNCOMMON_RARITY:
		return COMMON_RARITY;
		break;
	case RARE_RARITY:
		return UNCOMMON_RARITY;
		break;
	case EPIC_RARITY:
		return RARE_RARITY;
		break;
	case LEGENDARY_RARITY:
		return EPIC_RARITY;
		break;
	default:
		break;
	}
	return COMMON_RARITY;
}

void BlackSmith::SetTextureForEquipement(EquipmentName _name)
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