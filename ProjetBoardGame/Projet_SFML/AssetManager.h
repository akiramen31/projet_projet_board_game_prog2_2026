#ifndef ASSET_MANAGER_H
#define ASSET_MANAGER_H

#include "Common.h"



class AssetManager
{
public:
	static sf::Sprite CreateSprite(sf::Texture _texture, sf::Vector2f _pos);
	static sf::Texture& GetAsset(std::string _path);
	static sf::RectangleShape CreateRectangle(sf::Vector2f _size, sf::Color _color, sf::Vector2f _pos);
	static sf::CircleShape CreateCircle(float _radius, sf::Color _color, sf::Vector2f _pos);
};






#endif 