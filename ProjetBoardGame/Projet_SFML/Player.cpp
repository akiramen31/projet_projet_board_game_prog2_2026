#include "Player.hpp"


Player::Player(int _HP, int _Damage, AnimationManager _animation, string _pathBattleScene) : playerSpriteAnimation(_animation)
{

	hp = _HP;
	maxHP = _HP;
	damage = _Damage;
	for (int i = 0; i < 2; i++)
	{
		Potion healthPotion;
		potionInventory.push_back(healthPotion);
	}


	//L'appel d'update animation ici est nécéssaire afin de mettre à jour le golbalBounds de l'animation gérer uniquement dans l'update

	playerSpriteAnimation.UpdateAnimation(0.00001f);
	sf::Vector2f playerSize = playerSpriteAnimation.GetSprite().getGlobalBounds().size;
	cout << playerSize.x << endl;
	playerSpriteAnimation.GetSprite().setOrigin({ playerSize.x / 2 , playerSize.y});



}


Player::~Player()
{
}

void Player::Draw(sf::RenderWindow* _window)
{
	_window->draw(playerSpriteAnimation.GetSprite());
}

void Player::Update(float _dt, sf::Vector2f _pos)
{
	playerSpriteAnimation.UpdateAnimation(_dt);
	//playerSpriteAnimation.GetSprite().setPosition(_pos);
}

int Player::GetHP()
{
	return hp;
}


int Player::GetDamage()
{
	return damage;
}


int Player::GetCoins()
{
	return coins;
}

int Player::GetCaseIndex()
{
	return caseIndex;
}

int Player::GetDiceAmount()
{
	return diceAmount;
}

int Player::GetTurnLeftCursed()
{
	return turnLeftCursed;
}

Equipment Player::GetEquipmentFromInventory(int _index)
{
	return Equipment(equipmentInventory[_index]);
}

float Player::GetVisualDamage()
{
	return visualDamage;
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
			SetHP((int)(hp + (maxHP * potionInventory[i].HealthRatio)));
			if (hp > maxHP)
			{
				hp = maxHP;
			}
			potionInventory[i].isEmpty = true;
			return;
		}
	}
}

void Player::SetCaseIndex(int _caseIndex)
{
	caseIndex = _caseIndex;
}


void Player::SetDamage(int _equipment1, int _equipment2)
{
	damage = _equipment1 + _equipment2;
}

void Player::SetHP(int _value)
{
	hp = _value;
}

void Player::SendToInventory(Equipment* _equipment)
{
	equipmentInventory.push_back(*_equipment);
}




void Player::Draw(sf::RenderWindow& _window)
{
	_window.draw(playerSpriteAnimation.GetSprite()); 
}
