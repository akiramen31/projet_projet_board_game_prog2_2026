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

	Player(int _HP, int _Damage, std::string _path);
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
	void SetCoin(int _value) { coins = _value; };

	void SendToInventory(Equipment* _equipment) { equipmentInventory.push_back(*_equipment); };

	std::vector<Potion> potionInventory;
	std::vector<Equipment> equipmentInventory;

	sf::Sprite GetSprite() { return sprite; };
	sf::Texture GetTexture() { return texture; };


	void Draw(sf::RenderWindow* _window) { _window->draw(sprite); };
	void Update(float _dt);

	int maxHP = 100;
	bool isAlive = true;

private:

	int hp = 100;
	int coins = 200;

	float visualDamage = 0;
	int damage = 25;

	int caseIndex = 0;

	sf::Sprite sprite;
	sf::Texture texture;
};



Player::Player(int _HP, int _Damage, std::string _path) : texture(_path), sprite(texture)
{
	hp = _HP;
	maxHP = _HP;
	damage = _Damage;
	for (int i = 0; i < 2; i++)
	{
		Potion healthPotion;
		potionInventory.push_back(healthPotion);
	}

}
Player::~Player()
{
}

Equipment Player::GetEquipmentFromInventory(int _index)
{
	return Equipment(equipmentInventory[_index]);
}

void Player::TakeDamage(int _Damage)
{
	hp -= _Damage;
	if (hp <= 0)
	{
		isAlive = false;
		hp = 0;
	}
}
void Player::UsePotion()
{
	for (int i = 0; i < potionInventory.size(); i++)
	{
		if (!potionInventory[i].isEmpty)
		{
			SetHP(hp +(maxHP * potionInventory[i].HealthRatio));

			if (hp > maxHP)
			{
				hp = maxHP;
			}
			potionInventory[i].isEmpty = true;
			return;
		}
	}
}
void Player::Update(float _dt)
{

}