#pragma once

#include <stdlib.h>
#include <vector>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
//#include "Equipments.hpp"

class Character
{
public:
	Character(int _HP, int _Damage, std::string _path);
	~Character();

	int GetHP() { return hp; };
	int GetDamage() { return damage; };
	float GetVisualDamage() { return visualDamage; };
	void TakeDamage(int _Damage);

	sf::Sprite GetSprite() { return sprite; };
	sf::Texture GetTexture() { return texture; };

	bool isAlive = true;

protected:
	int hp = 100;
	float visualDamage = 0;
	int damage = 0;
	
	sf::Sprite sprite;
	sf::Texture texture;

	//std::vector<Equipment> activeEquipments;
	
	//héritage player
	//bool EquipmentInventory[3][6] = {0};


};

Character::Character(int _HP, int _Damage, std::string _path): texture(_path) , sprite(texture)
{

	hp = _HP;
	damage = _Damage;

}

Character::~Character()
{

}



inline void Character::TakeDamage(int _Damage)
{
	hp -= _Damage;
	if (hp <= 0)
	{
		isAlive = false;
	}
}




