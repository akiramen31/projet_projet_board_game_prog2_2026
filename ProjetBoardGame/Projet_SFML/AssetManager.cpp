#include "AssetManager.h"


sf::Sprite AssetManager::CreateSprite(sf::Texture _texture, sf::Vector2f _pos)
{
	sf::Sprite sprite(_texture);
	sprite.setOrigin(sprite.getGlobalBounds().getCenter());
	sprite.setPosition(_pos);

	return sprite;
}

sf::Texture& AssetManager::GetAsset(std::string _path)
{
	sf::Texture texture(_path);

	return texture;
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