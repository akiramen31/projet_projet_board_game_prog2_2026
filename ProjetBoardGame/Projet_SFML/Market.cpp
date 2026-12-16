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

#include "Market.hpp"

MarketPlace::MarketPlace() : spriteBG(textureBG)
{
	if (!textureBG.loadFromFile("Assets/Market.png"))
	{
		std::cout << "Error loading background texture" << std::endl;
	}

	spriteBG = AssetManager::CreateSprite(textureBG, sf::Vector2f(0, 0), sf::Vector2f(0, 0), sf::Vector2f(0, 0));
	
}

void MarketPlace::EnterMarket()
{
}

void MarketPlace::ExitMarket()
{
}

void MarketPlace::Update()
{
}

void MarketPlace::Draw(sf::RenderWindow& _window)
{
}