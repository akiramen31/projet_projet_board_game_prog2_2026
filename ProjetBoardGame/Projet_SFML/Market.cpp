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

#include "Market.h"


MarketPlace::MarketPlace() : texture("Assets/TempForMarket/MediavelFree.png"), displayMarket(texture), casesForEquipment(texture)
{
	//Le chargement de l'écran du market
	displayMarket = AssetManager::CreateSprite(texture, { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 }, { MARKET_PLACE_SIZE_X / 2, MARKET_PLACE_SIZE_Y / 2 }, { DISPLAY_MARKET_SCALE_X, DISPLAY_MARKET_SCALE_Y });
	displayMarket.setTextureRect({{224, 37}, {MARKET_PLACE_SIZE_X, MARKET_PLACE_SIZE_Y}});

	//Création du sprite gérant tout les panneaux du market
	casesForEquipment = AssetManager::CreateSprite(texture, {0, 0}, {SIGN_SIZE_X / 2, SIGN_SIZE_Y / 2}, {3.f, 9.f});
	casesForEquipment.setTextureRect({ {1, 0},{SIGN_SIZE_X, SIGN_SIZE_Y} });
	

	//Chargement des cases du market avec leurs caractéristiques
	sf::Vector2f hitBoxDisplayMarket = displayMarket.getGlobalBounds().position;

	MarketCase temp = { BENEDICTION,{ BENEDICTION_SIGN_POSITION_X, hitBoxDisplayMarket.y + 220.f },{ 4.f, 4.f } };
	cases.push_back(temp);
	temp = { DICE_ROW,{ DICE_ROW_SIGN_POSITION_X, hitBoxDisplayMarket.y + 650.f }, {3.f, 3.f} };
	cases.push_back(temp);
	temp = { EQUIPMENT,{ hitBoxDisplayMarket.x + SPACE_INTER_SIGN, hitBoxDisplayMarket.y + SIGN_HEIGHT },{3.f, 9.f} };
	cases.push_back(temp);
	temp = { EQUIPMENT,{ hitBoxDisplayMarket.x + SPACE_INTER_SIGN * 2.f, hitBoxDisplayMarket.y + SIGN_HEIGHT },{ 3.f, 9.f } };
	cases.push_back(temp);
	temp = { EQUIPMENT,{ hitBoxDisplayMarket.x + SPACE_INTER_SIGN * 3.f, hitBoxDisplayMarket.y + SIGN_HEIGHT },{ 3.f, 9.f } };
	cases.push_back(temp);

}



void MarketPlace::Draw(sf::RenderWindow& _window)
{
	if (marketIsActive)
	{
		
		_window.draw(displayMarket);

		for (int i = 0; i < cases.size(); i++)
		{
			casesForEquipment.setPosition(cases[i].casePosition);
			casesForEquipment.setRotation(sf::degrees(0.f));
			casesForEquipment.setScale(cases[i].scale);

			if (cases[i].caseType == BENEDICTION)
			{
				casesForEquipment.setRotation(sf::degrees(45.f));
			}
			
			



			_window.draw(casesForEquipment);	

		}



	}



}