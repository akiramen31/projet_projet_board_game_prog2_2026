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

	void SetBlackSmithActivate(bool _state) { blackSmithActive = _state; };
	bool GetBlackSmithActivate() { return blackSmithActive; };

	float GetTimerBlackSmithActivate() { return timerBlackSmithActivate; };
	void SetTimerBlackSmithActivate(float _value) { timerBlackSmithActivate = _value; };
	void IncrementeTimerBlackSmithActivate(float _dt) { timerBlackSmithActivate += _dt; };

	void ExitBlackSmith(InventoryManager* _inventory);

	bool GetIsEquipmentInForge() { return isEquipmentInForge; };
	void SetIsEquipmentInForge(bool _state) { isEquipmentInForge = _state; };

private:
	std::string EquipementDataToString(Equipment* _equipement);

	EquipmentRarity GetPrecendentRarity(EquipmentRarity _rarity);

	void SetTextureForEquipement(EquipmentName _name);

	sf::Texture textureBlackSmithBackGround;
	sf::Sprite spriteBlackSmithBackground;

	sf::Texture textureEquipmentSlot;
	sf::Sprite spriteEquipmentSlotBeforeUpgrade;
	sf::Sprite spriteEquipmentSlotAfterUpgrade;

	sf::Texture textureEquipments;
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

	int playerCoin = 0;

	bool isEquipmentInForge = false;

	bool isMousePressed = false;


	bool blackSmithActive = false;

	float timerBlackSmithActivate = 0.0f;

	sf::SoundBuffer buyUpgradeBuffer;
	sf::Sound buyUpgradeSound;
		
	sf::SoundBuffer legendaryBuffer;
	sf::Sound legendarySound;

};
#pragma endregion
#endif