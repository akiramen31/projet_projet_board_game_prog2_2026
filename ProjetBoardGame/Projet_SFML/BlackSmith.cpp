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

BlackSmith::BlackSmith() : textureBlackSmithBackGround("Assets/BlackSmith/IDEA_OF_BLACKSMITH.png"), blackSmithBackgroundSprite(textureBlackSmithBackGround),
textureEquipmentSlot("Assets/BlackSmith/EQUIPMENT_SLOT_BLACKSMITH.png"), equipmentSlotBeforeUpgradeSprite(textureEquipmentSlot), equipmentSlotAfterUpgradeSprite(textureEquipmentSlot),
textureCostContainer("Assets/BlackSmith/COST_BLACKSMITH.png"), costContainerSprite(textureCostContainer),
textureUpgradeButton("Assets/BlackSmith/UPGRADE_BUTTON_BLACKSMITH.png"), upgradeButtonSprite(textureUpgradeButton)
{
	if (!textureBlackSmithBackGround.loadFromFile("Assets/IDEA_OF_BLACKSMITH.png"))
	{
		std::cout << "Error loading background texture" << std::endl;
	}
	if (!textureEquipmentSlot.loadFromFile("Assets/BlackSmith/EQUIPMENT_SLOT_BLACKSMITH.png"))
	{
		std::cout << "Error loading equipmentSlot texture" << std::endl;
	}
	if (!textureCostContainer.loadFromFile("Assets/BlackSmith/COST_BLACKSMITH.png"))
	{
		std::cout << "Error loading cost container texture" << std::endl;
	}
	if (!textureUpgradeButton.loadFromFile("Assets/BlackSmith/UPGRADE_BUTTON_BLACKSMITH.png"))
	{
		std::cout << "Error loading upgrade button texture" << std::endl;
	}

	blackSmithBackgroundSprite.setTexture(textureBlackSmithBackGround, true);
	equipmentSlotBeforeUpgradeSprite.setTexture(textureEquipmentSlot, true);
	equipmentSlotAfterUpgradeSprite.setTexture(textureEquipmentSlot, true);
	costContainerSprite.setTexture(textureCostContainer, true);
	upgradeButtonSprite.setTexture(textureUpgradeButton, true);

	blackSmithBackgroundSprite.setOrigin(sf::Vector2f(textureBlackSmithBackGround.getSize().x / 2.f, textureBlackSmithBackGround.getSize().y / 2.f));
	equipmentSlotBeforeUpgradeSprite.setOrigin(sf::Vector2f(textureEquipmentSlot.getSize().x / 2.f, textureEquipmentSlot.getSize().y / 2.f));
	equipmentSlotAfterUpgradeSprite.setOrigin(sf::Vector2f(textureEquipmentSlot.getSize().x / 2.f, textureEquipmentSlot.getSize().y / 2.f));
	costContainerSprite.setOrigin(sf::Vector2f(textureCostContainer.getSize().x / 2.f, textureCostContainer.getSize().y / 2.f));
	upgradeButtonSprite.setOrigin(sf::Vector2f(textureUpgradeButton.getSize().x / 2.f, textureUpgradeButton.getSize().y / 2.f));

	sf::Vector2i upgradeButtonPos = sf::Vector2i(45, 60);
	sf::Vector2i equipmentBeforeUpgradePos = sf::Vector2i(-165, -70);
	sf::Vector2i equipmentAfterUpgradePos = sf::Vector2i(45, -70);
	sf::Vector2i costContainerPos = sf::Vector2i(-60, -70);


	blackSmithBackgroundSprite.setPosition(sf::Vector2f(SCREEN_WIDTH * 1.5, SCREEN_HEIGHT * 1.5));
	equipmentSlotBeforeUpgradeSprite.setPosition(sf::Vector2f(((SCREEN_WIDTH * 1.5) + equipmentBeforeUpgradePos.x), (SCREEN_HEIGHT * 1.5) + equipmentBeforeUpgradePos.y));
	equipmentSlotAfterUpgradeSprite.setPosition(sf::Vector2f((SCREEN_WIDTH * 1.5) + equipmentAfterUpgradePos.x, (SCREEN_HEIGHT * 1.5) + equipmentAfterUpgradePos.y));
	costContainerSprite.setPosition(sf::Vector2f((SCREEN_WIDTH * 1.5) + costContainerPos.x, (SCREEN_HEIGHT * 1.5) + costContainerPos.y));
	upgradeButtonSprite.setPosition(sf::Vector2f(((SCREEN_WIDTH * 1.5) + upgradeButtonPos.x), ((SCREEN_HEIGHT * 1.5) + upgradeButtonPos.y)));



	if (!font.openFromFile(FONT))
	{
		std::cout << "Impossible de charger " << FONT << std::endl;
		return;
	}
}

void BlackSmith::UpdateBlackSmith(float _dt, InventoryManager _inventory, bool _isEquipmentTaken)
{
	sf::Vector2i mosPos = sf::Mouse::getPosition();

	//	cout << mosPos.x << " " << mosPos.y << endl;

	sf::IntRect baseStats = { { 138, 60 },{ 346, 466 } };

	if (baseStats.contains(mosPos) && _isEquipmentTaken)
	{


		if (_inventory.GetIsEquipmentTaken())
		{
			_inventory.GetEquipementInHand();
			_inventory.SetIsEquipementInHand(false);
		}
	}

}



BlackSmith::~BlackSmith()
{

}

void BlackSmith::DrawBlackSmith(sf::RenderWindow& _window, InventoryManager _inventory)
{
	_window.draw(blackSmithBackgroundSprite);
	_window.draw(upgradeButtonSprite);
	_window.draw(equipmentSlotBeforeUpgradeSprite);
	_window.draw(equipmentSlotAfterUpgradeSprite);
	_window.draw(costContainerSprite);

	_inventory.Draw(_window);


}