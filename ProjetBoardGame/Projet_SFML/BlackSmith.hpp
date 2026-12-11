#pragma once
#ifndef BLACKSMITH_H
#define BLACKSMITH_H

#include "Common.h"
#include "Inventory.hpp"

#define DISPLAY_BLACKSMITH_SIZE_X 97
#define DISPLAY_BLACKSMITH_SIZE_Y 60

#define SPRITE_HUD_WIDTH 65
#define SPRITE_HUD_HEIGHT 76


//typedef enum HUDState
//{
//	COST_SIGN,
//	BUTTON_PUSH,
//	UPGRADE_STATS,
//	INVENTORY
//
//}HUDState;
//
//typedef struct HUDBlackSmith
//{
//	sf::Vector2f position;
//	sf::Vector2f scale;
//	HUDState state;
//
//}HUDBlackSmith;


class BlackSmith
{
public:

	BlackSmith();
	~BlackSmith();

	
	void UpdateBlackSmith(float _dt, InventoryManager _inventory, bool _isEquipmentTaken);

	void DrawBlackSmith(sf::RenderWindow& _window, InventoryManager _inventory);

private:
	sf::Texture textureBlackSmithBackGround;
	sf::Sprite blackSmithBackgroundSprite;

	sf::Texture textureEquipmentSlot;
	sf::Sprite equipmentSlotBeforeUpgradeSprite;
	sf::Sprite equipmentSlotAfterUpgradeSprite;

	sf::Texture textureUpgradeButton;
	sf::Sprite upgradeButtonSprite;

	sf::Texture textureCostContainer;
	sf::Sprite costContainerSprite;

	sf::Font font;
};
#endif