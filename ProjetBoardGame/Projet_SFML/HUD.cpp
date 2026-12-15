#include "HUD.hpp"

sf::Vector2f HUDManager::basePosition = sf::Vector2f(0.f, 0.f);

HUDManager::HUDManager(int* _playerHP, int* _playerDamage, int* _playerBlock, int* _playerCoins) : hudTexture("Assets/Ui/hud.png"), hudSprite(hudTexture), lifebarSprite(hudTexture)
{
	HUDManager::basePosition = sf::Vector2f((SCREEN_WIDTH * 2.5f) - 240, (SCREEN_HEIGHT * 1.5f) - 135);
	hudSprite.setTextureRect({ { 0,0 },{ 84,50 } });
	lifebarSprite.setTextureRect({ { 84,0 },{ 68,5 } });
	hudSprite.setPosition(sf::Vector2f(basePosition.x, basePosition.y));
	lifebarSprite.setPosition(sf::Vector2f(basePosition.x + 85, basePosition.y));
	playerHP = _playerHP;
	playerDamage = _playerDamage;
	playerBlock = _playerBlock;
	playerCoins = _playerCoins;
}

void HUDManager::Update()
{

}

void HUDManager::Draw(sf::RenderWindow& _window)
{
	_window.draw(hudSprite);
	_window.draw(lifebarSprite);
}

HUDManager::~HUDManager()
{}