#pragma once
#ifndef BLACKSMITH_H
#define BLACKSMITH_H

#include "Common.h"
#include "Inventory.hpp"
#include "Player.hpp"

#pragma region Akira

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


	void UpdateBlackSmith(sf::RenderWindow& _window, float _dt, InventoryManager* _inventory, Player& _player);
	void DrawBlackSmith(sf::RenderWindow& _window);

	void ExitBlackSmith(InventoryManager* _inventory);
private:
	std::string EquipementDataToString(Equipment* _equipement);

	EquipmentRarity GetPrecendentRarity(EquipmentRarity _rarity);

	void SetTextureForEquipement(EquipmentName _name);

	sf::Texture textureBlackSmithBackGround;
	sf::Sprite spriteBlackSmithBackground;

	sf::Texture textureEquipmentSlot;
	sf::Sprite spriteEquipmentSlotBeforeUpgrade;
	sf::Sprite spriteEquipmentSlotAfterUpgrade;

	sf::Texture textureWeapon;
	sf::Sprite spriteEquipement;

	sf::Texture textureUpgradeButton;
	sf::Sprite spriteUpgradeButton;

	sf::Texture textureCostContainer;
	sf::Sprite spriteCostContainer;

	sf::Font font;

	Equipment* equipment;

	string equipmentBeforeUpgrade;
	string equipmentAfterUpgrade;
	int goldCost = 0;
	string stringGoldCost;

	bool isEquipmentInForge = false;
	bool isMousePressed = false;
};
#pragma endregion
#endif