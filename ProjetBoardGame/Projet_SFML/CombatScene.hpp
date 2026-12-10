#pragma once
#include "Common.h"

#include "Enemy.hpp"
#include "Player.hpp"
#include "Dice.hpp"


enum CombatSequence
{
	PLAYER_ROLL,
	ENEMY_ROLL,
	ENEMY_BLOCK,
	PLAYER_ACTION,
	ENEMY_ACTION
};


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
	void Update(sf::RenderWindow& _window, float _dt, Player& _player, Dice& _dice);
	void Draw(sf::RenderWindow& _window, Player& _player, Dice& _dice);

	float timer = 0.f;
	CombatSequence currentSequence = PLAYER_ROLL;

private:
	sf::Sprite backgroundSprite;
	sf::Texture backgroundTexture;

	sf::Sprite backgroundSprite2;
	sf::Vector2f skyOrigin;
	float skyOffset = 0.f;
	float skySpeed = 5.f;

	sf::Sprite wallSprite;
	sf::Texture wallTexture;

	sf::Sprite shadowSprite;
	sf::Texture shadowTexture;


};

