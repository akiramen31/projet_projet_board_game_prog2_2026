#include "Player.hpp"


Player::Player(int _HP, int _Damage, AnimationManager _animation, string _pathBattleScene) : playerSpriteAnimation(_animation), textureBattleScene(_pathBattleScene), battleSceneSprite(textureBattleScene)
{

	hp = _HP;
	maxHP = _HP;
	damage = _Damage;
	for (int i = 0; i < 2; i++)
	{
		Potion healthPotion;
		potionInventory.push_back(healthPotion);
	}

	battleSceneSprite.setOrigin({battleSceneSprite.getGlobalBounds().size.x / 2, battleSceneSprite.getGlobalBounds().size.y / 2 });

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
			SetHP(hp + (maxHP * potionInventory[i].HealthRatio));

			if (hp > maxHP)
			{
				hp = maxHP;
			}
			potionInventory[i].isEmpty = true;
			return;
		}
	}
}
void Player::Update(float _dt, sf::Vector2f _pos)
{
	playerSpriteAnimation.UpdateAnimation(_dt);
	playerSpriteAnimation.GetSprite().setPosition(_pos);

	battleSceneSprite.setPosition(playerSpriteAnimation.GetSprite().getPosition());
}

void Player::Draw(sf::RenderWindow& _window)
{
	if (isFighting)
	{
		_window.draw(battleSceneSprite);
	}


	_window.draw(playerSpriteAnimation.GetSprite()); 
}