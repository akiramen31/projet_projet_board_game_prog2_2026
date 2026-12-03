#pragma once
#include "Common.h"
#include "Equipment.hpp"

typedef struct Potion
{
	float HealthRatio = 0.3f;
	bool isEmpty = false;
}Potion;



class Player
{
public:

	Player(int _HP, int _Damage, AnimationManager _animation, string _pathBattleScene);
	~Player();

	int GetHP() { return hp; };
	int GetDamage() { return damage; };
	int GetCoins() { return coins; };
	int GetCaseIndex() { return caseIndex; };
	Equipment GetEquipmentFromInventory(int _index);
	float GetVisualDamage() { return visualDamage; };

	void TakeDamage(int _Damage);
	void UsePotion();
	void SetCaseIndex(int _caseIndex) { caseIndex = _caseIndex; };
	void SetDamage(int _equipment1, int _equipment2) { damage = _equipment1 + _equipment2; };
	void SetHP(int _value) { hp = _value; };

	void SendToInventory(Equipment* _equipment) { equipmentInventory.push_back(*_equipment); };

	std::vector<Potion> potionInventory;
	std::vector<Equipment> equipmentInventory;

	AnimationManager& GetAnimation() { return playerSpriteAnimation; };
	sf::Texture GetTexture() { return texture; };


	void Draw(sf::RenderWindow& _window);
	void Update(float _dt, sf::Vector2f _pos);

	void ActivateFight(bool _fight) { isFighting = _fight; };

	int maxHP = 100;
	bool isAlive = true;

private:

	int hp = 100;
	int coins = 200;

	float visualDamage = 0;
	int damage = 25;

	int caseIndex = 0;

	sf::Texture texture;
	AnimationManager playerSpriteAnimation;

	bool isFighting = true; 

	sf::Texture textureBattleScene;
	sf::Sprite battleSceneSprite;

};



