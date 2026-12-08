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

#include "Forge.hpp"


Forge::Forge() : textureForge("Assets/TempForMarket/FreeHorrorUI.png"), displayForge(textureForge), spriteHUD(textureForge)
{
	displayForge = AssetManager::CreateSprite(textureForge, { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 }, { DISPLAY_FORGE_SIZE_X / 2, DISPLAY_FORGE_SIZE_Y / 2 }, { 17.f, 17.f });
	displayForge.setTextureRect({{ 135, 4 }, {DISPLAY_FORGE_SIZE_X, DISPLAY_FORGE_SIZE_Y }});
	
	spriteHUD = AssetManager::CreateSprite(textureForge, {0, 0}, {0, 0}, {5.f, 5.f});
	spriteHUD.setTextureRect({ { 126, 131 } , {SPRITE_HUD_WIDTH, SPRITE_HUD_HEIGHT} });


	sf::Vector2f positionDisplay = displayForge.getGlobalBounds().position;
	sf::Vector2f sizeDisplay = displayForge.getGlobalBounds().size;

	HUDForge temp = { { positionDisplay.x + 100.f, positionDisplay.y + 100.f }, {5.f, 5.f}, COST_SIGN };
	hudForge.push_back(temp);
	temp = { {positionDisplay.x + 150.f, positionDisplay.y + 600.f} , {4.f, 2.f}, BUTTON_PUSH };
	hudForge.push_back(temp);
	temp = { {sizeDisplay.x - 250.f, positionDisplay.y + 100.f} , { 5.f, 9.f}, UPGRADE_STATS};
	hudForge.push_back(temp);
	temp = { { sizeDisplay.x / 2 - 500.f, sizeDisplay.y - 200.f}, {20.f, 2.f}, INVENTORY};
	hudForge.push_back(temp);

}


void Forge::DrawForge(sf::RenderWindow& _window)
{
	if (forgeIsActive)
	{
		_window.draw(displayForge);

		for (int i = 0; i < hudForge.size(); i++)
		{
			spriteHUD.setPosition(hudForge[i].position);
			spriteHUD.setScale(hudForge[i].scale);

			_window.draw(spriteHUD);
		}



	}

}