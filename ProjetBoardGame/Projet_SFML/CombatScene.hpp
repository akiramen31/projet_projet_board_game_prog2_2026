#pragma once
#include "Common.h"
#include "Enemy.hpp"
#include "Player.hpp"

class CombatScene
{
public:
	CombatScene();
	~CombatScene();

	sf::Vector2f playerSpawn;

	std::vector<sf::Vector2f> enemySpawns;
	std::vector<EnemyClass> enemies;

	void SetShadowsPosition();
	void SendEnemyToCombat(EnemyClass _enemy);
	void setPosition(sf::Vector2f _position);
	sf::Vector2f ImageToWorld(sf::Vector2f _pixel);

	void Load();
	void Update(sf::RenderWindow& _window, float _dt, Player& _player);
	void Draw(sf::RenderWindow& _window, Player& _player);

private:
	sf::Sprite backgroundSprite;
	sf::Texture backgroundTexture;

	sf::Sprite shadowSprite;
	sf::Texture shadowTexture;


};

