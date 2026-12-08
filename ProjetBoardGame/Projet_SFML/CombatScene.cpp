#include "CombatScene.hpp"

CombatScene::CombatScene() : backgroundTexture("Assets/CombatScene/Background.png"), backgroundSprite(backgroundTexture), shadowTexture("Assets/CombatScene/Shadow.png"), shadowSprite(shadowTexture)
{
	if (!backgroundTexture.loadFromFile("Assets/CombatScene/Background.png"))
	{
		std::cout << "Error loading background texture" << std::endl;

	}
	if (!shadowTexture.loadFromFile("Assets/CombatScene/SingleShadow.png"))
	{
		std::cout << "Error loading shadow texture" << std::endl;
	}
	backgroundSprite.setTexture(backgroundTexture, true);
	shadowSprite.setTexture(shadowTexture, true);

	unsigned height = backgroundTexture.getSize().y;
	unsigned width = backgroundTexture.getSize().x;

	backgroundSprite.setOrigin(sf::Vector2f(width / 2.f, height / 2.f));

	height = shadowTexture.getSize().y;
	width = shadowTexture.getSize().x;

	shadowSprite.setOrigin(sf::Vector2f(width / 2.f, height / 2.f));
}

CombatScene::~CombatScene()
{
}
sf::Vector2f CombatScene::ImageToWorld(sf::Vector2f _pixel)
{
	return backgroundSprite.getTransform().transformPoint(_pixel);
}

void CombatScene::SetShadowsPosition()
{
	enemySpawns.clear();

	enemySpawns.push_back(ImageToWorld({ 353.f, 187.f }));
	enemySpawns.push_back(ImageToWorld({ 323.f, 214.f }));
	enemySpawns.push_back(ImageToWorld({ 388.f, 213.f }));
	enemySpawns.push_back(ImageToWorld({ 355.f, 233.f }));
}

void CombatScene::SendEnemyToCombat(EnemyClass _enemy)
{
	enemies.push_back(_enemy);
}

void CombatScene::setPosition(sf::Vector2f _position)
{
	backgroundSprite.setPosition(_position);
	playerSpawn = ImageToWorld({ 139.f, 225.f });
	SetShadowsPosition();
}

void CombatScene::Update(sf::RenderWindow& _window, float _dt, Player& _player)
{
	for (int i = 0; i < enemies.size(); i++)
	{
		int width = enemies[i].GetAnimation().GetFrameWidth();
		int height = enemies[i].GetAnimation().GetFrameHeight();

		enemies[i].GetAnimation().GetSprite().setOrigin(sf::Vector2f(width / 2.f, height));
		enemies[i].GetAnimation().GetSprite().setScale(sf::Vector2f(-1.f, 1.f));
		enemies[i].Update(_dt);
	}
	_player.GetAnimation().GetSprite().setScale(sf::Vector2f(1.f, 1.f));
	_player.GetAnimation().GetSprite().setPosition(playerSpawn);
}

void CombatScene::Draw(sf::RenderWindow& _window, Player& _player)
{
	_window.draw(backgroundSprite);

	for (int i = 0; i < enemies.size(); i++)
	{
		shadowSprite.setPosition(enemySpawns[i]);
		enemies[i].GetAnimation().GetSprite().setPosition(enemySpawns[i]);
		_window.draw(shadowSprite);

		_window.draw(enemies[i].GetAnimation().GetSprite());
	}

		shadowSprite.setPosition(playerSpawn);
		_window.draw(shadowSprite);

}
