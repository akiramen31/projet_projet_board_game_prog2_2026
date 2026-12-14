#pragma once
#ifndef MARKET_H
#define MARKET_H


#include "Common.h"
//#include "Equipment.hpp"

#define MARKET_PLACE_SIZE_X 160
#define MARKET_PLACE_SIZE_Y 90
#define MARKET_PLACE_SCALE (sf::Vector2f){5.f, 5.f}
#define SPACE_INTER_SIGN 100.f
#define SIGN_HEIGHT 125.f

#define DICE_ROW_SIGN_POSITION_X (SCREEN_WIDTH - 275.f)
#define BENEDICTION_SIGN_POSITION_X (SCREEN_WIDTH - 500.f)

#define DISPLAY_MARKET_SCALE_X 3.f
#define DISPLAY_MARKET_SCALE_Y 3.f

#define SIGN_SIZE_X 58
#define SIGN_SIZE_Y 96

#define SCALE_CASE_X 1.f
#define SCALE_CASE_Y 1.f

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

	//void LoadNewEquipmentInMarket();
	//void DeleteEquipmentInMarket();

	//Méthode qui calcule l'or retiré du joueur en fonction de ce qu'il achète
	void ComputeGoldWhenPlayerBuy();
	//Méthode qui calcule l'or gagné du joueur en fonction de ce qu'il vend
	void ComputeGoldWhenPlayerSell();

	//Méthode permettant d'afficher ou non le market
	void ActivateMarket(bool _isActive) { marketIsActive = _isActive; };

	void Update();
	void Draw(sf::RenderWindow& _window);

	void SetTimerMarketIsActive(float _value) { timerMarketIsActive = _value; };
	void IncrementeTimerMarketIsActive(float _dt) { timerMarketIsActive += _dt; };
	float GetTimerMarketIsActive() { return timerMarketIsActive; };

	bool GetMarketIsActive() { return marketIsActive; };

private:

	//Objet équipement à afficher dans le marché de manière aléatoire et que le joueur pourra acheter
	int objectInMarket;

	sf::Texture texture;
	sf::Sprite displayMarket;
	sf::Sprite casesForEquipment;
	sf::Sprite caseForBenediction;
	sf::Sprite caseForDice;


	std::vector<MarketCase> cases;


	bool marketIsActive = false;
	float timerMarketIsActive = 0.0f;

};



#endif 