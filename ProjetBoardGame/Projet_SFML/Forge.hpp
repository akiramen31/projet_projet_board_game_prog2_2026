#pragma once
#ifndef FORGE_H
#define FORGE_H

#include "Common.h"

#define DISPLAY_FORGE_SIZE_X 97
#define DISPLAY_FORGE_SIZE_Y 60

#define SPRITE_HUD_WIDTH 65
#define SPRITE_HUD_HEIGHT 76


typedef enum HUDState
{
	COST_SIGN,
	BUTTON_PUSH,
	UPGRADE_STATS,
	INVENTORY

}HUDState;

typedef struct HUDForge
{
	sf::Vector2f position;
	sf::Vector2f scale;
	HUDState state;

}HUDForge;


class Forge
{
public:

	Forge();
	~Forge() {};

	void DrawForge(sf::RenderWindow& _window);
	void ActivateForge(bool _isActive) { forgeIsActive = _isActive; };

private:

	sf::Sprite displayForge;
	sf::Texture textureForge;

	sf::Sprite spriteHUD;

	std::vector<HUDForge> hudForge;


	bool forgeIsActive = true;
};





#endif 