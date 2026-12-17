#include "HUD.hpp"

sf::Vector2f HUDManager::basePosition = sf::Vector2f(0.f, 0.f);

HUDManager::HUDManager() : hudTexture("Assets/Ui/hud.png"), hudSprite(hudTexture), lifebarSprite(hudTexture), damageText(font), blockText(font), coinsText(font)
{


	HUDManager::basePosition = sf::Vector2f((SCREEN_WIDTH * 2.5f) - 238, (SCREEN_HEIGHT * 1.5f) - 133);
	hudSprite.setTextureRect({ { 0,0 },{ 84,50 } });
	hudSprite.setScale({ 1.5f, 1.5f });
	lifebarSprite.setTextureRect({ { 84,0 },{ 68,5 } });
	lifebarSprite.setScale({ 1.5f, 1.5f });
	hudSprite.setPosition(sf::Vector2f(basePosition.x, basePosition.y));
	lifebarSprite.setPosition(sf::Vector2f(basePosition.x + 21, basePosition.y));
	if (!font.openFromFile(FONT))
	{
		std::cout << "Impossible de charger " << FONT << std::endl;
		return;
	}
	coinsText.setCharacterSize(50);
	coinsText.setScale(sf::Vector2f(0.2, 0.2));
	coinsText.setOutlineColor(sf::Color::Black);
	coinsText.setOutlineThickness(5.f);
	coinsText.setPosition(sf::Vector2f(basePosition.x + 21, basePosition.y + 19));
	// 10 for the scale 1

	damageText.setCharacterSize(50);
	damageText.setScale(sf::Vector2f(0.2, 0.2));
	damageText.setOutlineColor(sf::Color::Black);
	damageText.setOutlineThickness(5.f);
	damageText.setPosition(sf::Vector2f(basePosition.x + 21, basePosition.y + 40));
	// 23 for the scale 1

	blockText.setCharacterSize(50);
	blockText.setScale(sf::Vector2f(0.2, 0.2));
	blockText.setOutlineColor(sf::Color::Black);
	blockText.setOutlineThickness(5.f);
	blockText.setPosition(sf::Vector2f(basePosition.x + 21, basePosition.y + 58));
	//14 for the normal scale and 37
}

void HUDManager::Update(int _playerHP, int _playerMaxHP, int _playerDamage, int _playerBlock, int _playerCoins, sf::RenderWindow& _window)
{
	playerMaxHP = _playerMaxHP;
	playerHP = _playerHP;
	playerDamage = _playerDamage;
	playerBlock = _playerBlock;
	playerCoins = _playerCoins;

	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);

	lifebarSprite.setTextureRect({ { 84,0 },{ (int)(68.f),5 } });
	if (lifebarSprite.getGlobalBounds().contains(worldPos))
	{
		hpBarHover = true;
	}
	else
	{
		hpBarHover = false;
	}

	float pourcentHPBar = (float)((float)playerHP / (float)playerMaxHP);
	if (pourcentHPBar > 1)
	{
		pourcentHPBar = 1;
	}

	lifebarSprite.setTextureRect({ { 84,0 },{ (int)(68.f * pourcentHPBar),5 } });



}

void HUDManager::Draw(sf::RenderWindow& _window)
{
	_window.draw(hudSprite);
	_window.draw(lifebarSprite);

	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);

	sf::Text HP_on_maxHP(font);

	if (hpBarHover)
	{
		HP_on_maxHP.setCharacterSize(50);
		HP_on_maxHP.setScale(sf::Vector2f(0.125, 0.125));
		HP_on_maxHP.setOutlineColor(sf::Color::Black);
		HP_on_maxHP.setOutlineThickness(5.f);
		HP_on_maxHP.setString("  " + std::to_string(playerHP) + " / " + std::to_string(playerMaxHP));
		HP_on_maxHP.setPosition(sf::Vector2f(float(worldPos.x), float(worldPos.y)));
		_window.draw(HP_on_maxHP);
	}

	blockText.setString(std::to_string(playerBlock));
	damageText.setString(std::to_string(playerDamage));
	coinsText.setString(std::to_string(playerCoins));

	_window.draw(damageText);
	_window.draw(blockText);
	_window.draw(coinsText);
}

HUDManager::~HUDManager()
{}