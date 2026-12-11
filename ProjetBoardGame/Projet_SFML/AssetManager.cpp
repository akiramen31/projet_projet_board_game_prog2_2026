// Biggest part made by : Loris
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//

#include "AssetManager.h"


sf::Sprite AssetManager::CreateSprite(sf::Texture& _texture, sf::Vector2f _pos, sf::Vector2f _origin, sf::Vector2f _scale)
{
	sf::Sprite sprite(_texture);
	sprite.setOrigin(_origin);
	sprite.setPosition(_pos);
	sprite.setScale(_scale);
	

	return sprite;
}



sf::RectangleShape AssetManager::CreateRectangle(sf::Vector2f _size, sf::Color _color, sf::Vector2f _pos)
{
	sf::RectangleShape rect;
	rect.setSize(_size);
	rect.setOrigin({_size.x / 2, _size.y / 2});
	rect.setFillColor(_color);
	rect.setPosition(_pos);

	return rect;


}

sf::CircleShape AssetManager::CreateCircle(float _radius, sf::Color _color, sf::Vector2f _pos)
{
	sf::CircleShape circle;

	circle.setRadius(_radius);
	circle.setOrigin({ _radius, _radius });
	circle.setFillColor(_color);
	circle.setPosition(_pos);

	return circle;


}