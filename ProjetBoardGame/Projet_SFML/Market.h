#pragma once
#ifndef MARKET_H
#define MARKET_H


#include "Common.h"

#define MARKET_PLACE_SIZE_X 32 
#define MARKET_PLACE_SIZE_Y 23
#define MARKET_PLACE_SCALE (sf::Vector2f){5.f, 5.f}
#define SPACE_INTER_SIGN 400.f
#define SIGN_HEIGHT 450.f

#define DICE_ROW_SIGN_POSITION_X (SCREEN_WIDTH - 275.f)
#define BENEDICTION_SIGN_POSITION_X (SCREEN_WIDTH - 250.f)

#define DISPLAY_MARKET_SCALE_X 55.f
#define DISPLAY_MARKET_SCALE_Y 40

#define SIGN_SIZE_X 73
#define SIGN_SIZE_Y 93


typedef enum MarketCaseEnum
{
	BENEDICTION,
	DICE_ROW,
	EQUIPMENT

}MarketCaseEnum;

typedef struct MarketCase
{
	MarketCaseEnum caseType;
	sf::Vector2f casePosition;
	sf::Vector2f scale;

}MarketCase;


class MarketPlace
{
public:

	MarketPlace();
	~MarketPlace() {};

	//Méthode qui calcule l'or retiré du joueur en fonction de ce qu'il achète
	void ComputeGoldWhenPlayerBuy();
	//Méthode qui calcule l'or gagné du joueur en fonction de ce qu'il vend
	void ComputeGoldWhenPlayerSell();

	//Méthode permettant d'afficher ou non le market
	void ActivateMarket(bool _isActive) { marketIsActive = _isActive; };

	void Update();
	void Draw(sf::RenderWindow& _window);


private:

	//Objet équipement à afficher dans le marché de manière aléatoire et que le joueur pourra acheter
	int objectInMarket;

	sf::Texture texture;
	sf::Sprite displayMarket;
	sf::Sprite casesForEquipment;

	vector<MarketCase> cases;


	bool marketIsActive = false;

};



#endif 