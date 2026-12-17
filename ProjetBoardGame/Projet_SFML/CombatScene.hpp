#pragma once
#include "Common.h"

#include "Enemy.hpp"
#include "Player.hpp"
#include "Dice.hpp"
#include "Inventory.hpp"
//made by Kilian, only temporary, will clean it tonight

#define X_ACTION_TABLE_ENEMY 182
#define Y_ACTION_TABLE_ENEMY 61

enum CombatSequence
{
	PLAYER_ROLL,
	ENEMY_ROLL,
	ENEMY_PREPARATION,
	PLAYER_ACTION,
	ENEMY_ACTION,
	VICTORY,
	DEFEAT
};

class CombatScene
{
public:
	CombatScene();
	~CombatScene();

	sf::Vector2f playerSpawn;

	std::vector<sf::Vector2f> enemySpawns;
	std::vector<EnemyClass> enemies;
	std::vector<int> enemyDiceValues;

	std::vector<Equipment*> equipmentsInCombat;
	std::vector<Equipment*> equipmentsInCombat2;
	sf::Shader whiteShader;

	void SetShadowsPosition();
	void SendEnemyToCombat(EnemyClass _enemy);
	void setPosition(sf::Vector2f _position);
	void StartCombat(const std::vector<EnemyClass>& _enemies);
	void EndCombat(Player& _player, InventoryManager& _inventoryManager, LootableEquipmentManager& _lootableManager);
	bool IsVictory() const { return victoryReached; }
	bool IsDefeat() const { return defeatReached; }
	bool GetHasEnemies() { return !enemies.empty(); };
	sf::Vector2f ImageToWorld(sf::Vector2f _pixel);

	void Load();
	void Update(sf::RenderWindow& _window, float _dt, Player& _player, Dice& _dice, Dice& _dice2, InventoryManager& _inventoryManager);
	void Draw(sf::RenderWindow& _window, Player& _player, Dice& _dice, Dice& _dice2);

	float timer = 0.f;
	float timerCursor = 0.f;
	CombatSequence currentSequence = PLAYER_ROLL;

	float enemyRollDuration = 1.5f;
	float diceFrameRate = 10.f;

	bool playerDiceRolled = false;


	float victoryDuration = 1.5f;
	float defeatDuration = 1.5f;

	bool victoryReached = false;
	bool defeatReached = false;
	float resultDisplayDuration = 1.f;

	void LaunchBattle(Player& _player);

private:
	void DrawEnemyDice(sf::RenderWindow& _window, Dice& _dice, unsigned _index, int _value, sf::Vector2f _position);
	void RollEnemyDices();
	void DrawDiceFace(sf::RenderWindow& _window, Dice& _dice, int _value, sf::Vector2f _position);
	void StartBattle(Player& _player, const std::vector<EnemyClass>& _enemies);

	sf::Texture backgroundTexture;
	sf::Sprite backgroundSprite;
	sf::Sprite backgroundSprite2;

	sf::Vector2f skyOrigin;
	float skyOffset = 0.f;
	float skySpeed = 5.f;

	sf::Texture wallTexture;
	sf::Sprite wallSprite;

	sf::Texture shadowTexture;
	sf::Sprite shadowSprite;

	sf::Texture ActionBlockTexture;
	sf::Sprite ActionBlockSprite;

	sf::Texture ActionAttackTexture;
	sf::Sprite ActionAttackSprite;

	sf::Texture ActionDoubleAttackTexture;
	sf::Sprite ActionDoubleAttackSprite;

	sf::Texture ActionBlockAttackTexture;
	sf::Sprite ActionBlockAttackSprite;

	sf::Texture ActionCurseTexture;
	sf::Sprite ActionCurseSprite;

	// ALICE PART
	sf::Texture actionTableTexture;
	sf::Sprite actionTableSprite;
	sf::Texture enemyDescriptionTexture;
	sf::Sprite enemyDescriptionSprite;
	sf::Sprite enemyLifeBarSprite;

	sf::Font font;
	sf::Text enemyDescription;

	bool EnemyDescriptionIsActive = false;
	float timerPressed = 0.f;
	// END OF ALICE PART


	sf::SoundBuffer fireBallBuffer;
	sf::SoundBuffer swordAttackBuffer;

	sf::Sound fireBallSound;
	sf::Sound swordAttackSound;

};