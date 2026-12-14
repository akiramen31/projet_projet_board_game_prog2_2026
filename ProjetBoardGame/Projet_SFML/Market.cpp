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


#include "Equipment.hpp".h"


MarketPlace::MarketPlace() : texture("Assets/Market/Market holder2.png"), displayMarket(texture), casesForEquipment(texture), caseForBenediction(texture), caseForDice(texture)
{
	//Le chargement de l'écran du market
	displayMarket = AssetManager::CreateSprite(texture, { SCREEN_WIDTH / 2, (SCREEN_HEIGHT / 2) - 120.f }, { MARKET_PLACE_SIZE_X / 2, MARKET_PLACE_SIZE_Y / 2 }, { DISPLAY_MARKET_SCALE_X, DISPLAY_MARKET_SCALE_Y });
	displayMarket.setTextureRect({{0, 0}, {MARKET_PLACE_SIZE_X, MARKET_PLACE_SIZE_Y}});



	//Création du sprite gérant tout les panneaux du market
	casesForEquipment = AssetManager::CreateSprite(texture, {0, 0}, {SIGN_SIZE_X / 2, SIGN_SIZE_Y / 2}, {1.f, 3.f});
	casesForEquipment.setTextureRect({ {202, 0},{SIGN_SIZE_X, SIGN_SIZE_Y} });
	

	//Chargement des cases du market avec leurs caractéristiques
	sf::Vector2f hitBoxDisplayMarket = displayMarket.getGlobalBounds().position;

	//caseForBenediction.setPosition({ hitBoxDisplayMarket.x + 260.f, hitBoxDisplayMarket.y + 50.f});
	caseForBenediction = AssetManager::CreateSprite(texture, { hitBoxDisplayMarket.x + 400.f, hitBoxDisplayMarket.y  + 90.f}, { 42, 42 }, { 1.2f, 1.2f });
	caseForBenediction.setTextureRect({ {361, 0},{83, 84} });
	
	
	MarketCase temp = { EQUIPMENT,{ hitBoxDisplayMarket.x + SPACE_INTER_SIGN , hitBoxDisplayMarket.y + SIGN_HEIGHT },{SCALE_CASE_X, SCALE_CASE_Y} };
	cases.push_back(temp);
	temp = { EQUIPMENT,{ hitBoxDisplayMarket.x + SPACE_INTER_SIGN * 2.f, hitBoxDisplayMarket.y + SIGN_HEIGHT },{ SCALE_CASE_X, SCALE_CASE_Y } };
	cases.push_back(temp);
	temp = { EQUIPMENT,{ hitBoxDisplayMarket.x + SPACE_INTER_SIGN * 3.f, hitBoxDisplayMarket.y + SIGN_HEIGHT },{ SCALE_CASE_X, SCALE_CASE_Y } };
	cases.push_back(temp);


	caseForDice = AssetManager::CreateSprite(texture, {hitBoxDisplayMarket.x + 420.f, hitBoxDisplayMarket.y + 200.f}, {26 / 2, 27 / 2}, {1.f, 1.f});
	caseForDice.setTextureRect({ { 302, 13 },{ 28, 27 } });


}

void MarketPlace::Update()
{
	if (marketIsActive)
	{
		cout << "tab" << endl;
		if (KEY(KEY_CHOICE::P))
		{
			marketIsActive = false;
			return;
		}


	}

}

void MarketPlace::Draw(sf::RenderWindow& _window)
{
	if (marketIsActive)
	{
		_window.draw(displayMarket);
		_window.draw(caseForBenediction);
		_window.draw(caseForDice);

		for (int i = 0; i < cases.size(); i++)
		{
			casesForEquipment.setPosition(cases[i].casePosition);
			casesForEquipment.setRotation(sf::degrees(0.f));
			casesForEquipment.setScale(cases[i].scale);

			_window.draw(casesForEquipment);	

		}
	}
}


EquipmentName GetEquipmentName(int _nameValue)
{
	switch (_nameValue)
	{
	case 0:
		return SWORD;
	case 1:
		return SCIMITAR;
	case 2:
		return DAGGER;
	case 3:
		return SPEAR;
	case 4:
		return AXE;
	case 5:
		return MULTISPELL;
	case 6:
		return MONOSPELL;
	case 7:
		return HELMET;
	case 8:
		return CHESTPLATE;
	case 9:
		return SHIELD;
	case 10:
		return SPIKE_SHIELD;
	default:
		break;


	}


}