// Biggest part made by : Loris
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//
//Loris Start

#pragma once
#ifndef ASSET_MANAGER_H
#define ASSET_MANAGER_H

#include "Common.h"



class AssetManager
{
private:
	AssetManager() = default;
	~AssetManager() = default;

public:

	AssetManager(const AssetManager&) = delete;
	AssetManager& operator=(const AssetManager&) = delete;

	static AssetManager& GetInstance() { static AssetManager assetManagerInstance; return assetManagerInstance; };

	static sf::Sprite CreateSprite(sf::Texture& _texture, sf::Vector2f _pos, sf::Vector2f _origin, sf::Vector2f _scale);
	static sf::RectangleShape CreateRectangle(sf::Vector2f _size, sf::Color _color, sf::Vector2f _pos);
	static sf::CircleShape CreateCircle(float _radius, sf::Color _color, sf::Vector2f _pos);
};






#endif 

//Loris End