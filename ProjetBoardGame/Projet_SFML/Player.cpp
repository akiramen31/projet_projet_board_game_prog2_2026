#include "Player.hpp"

//Made by Kilian and the move function is made by Loris with the animation thing
Player::Player(int _HP, int _Damage, AnimationManager _animation, string _pathBattleScene) : playerSpriteAnimation(_animation)
{
	// Base stats of the player
	hp = _HP;
	maxHP = _HP;
	damage = _Damage;

	// Adding 2 potions to the player's inventory at the creation of the player, each potion restores 30% of the player's maximum health
	for (int i = 0; i < 2; i++)
	{
		Potion healthPotion;
		potionInventory.push_back(healthPotion);
	}



	playerSpriteAnimation.UpdateAnimation(0.00001f);
	sf::Vector2f playerSize = playerSpriteAnimation.GetSprite().getGlobalBounds().size;
	cout << playerSize.x << endl;
	playerSpriteAnimation.GetSprite().setOrigin({ playerSize.x / 2 , playerSize.y});



}


Player::~Player()
{
}

void Player::Draw(sf::RenderWindow& _window)
{
	_window.draw(playerSpriteAnimation.GetSprite());
}

void Player::Update(float _dt, sf::Vector2f _pos)
{
	playerSpriteAnimation.UpdateAnimation(_dt);
	//playerSpriteAnimation.GetSprite().setPosition(_pos);
}

// Baic getters and setters for the player's attributes, including health, damage, coins, and inventory management.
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


// Function to handle the player taking damage, updating health and alive status accordingly.
void Player::TakeDamage(int _Damage)
{
	hp -= _Damage;
	if (hp <= 0)
	{
		isAlive = false;
		hp = 0;
	}
}

// Function to use a potion from the player's inventory, restoring health based on the potion's health ration
void Player::UsePotion()
{
	for (int i = 0; i < potionInventory.size(); i++)
	{
		if (!potionInventory[i].isEmpty)
		{
			SetHP((int)(hp + (maxHP * potionInventory[i].HealthRatio)));
			// Make sure that the player's health does not exceed the maximum health after using a potion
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


//Test function before having real equipment and inventory system, it will be replaced by a more complex function that takes into account the equipment's stats and effects on the player's damage.
void Player::SetDamage(int _equipment1, int _equipment2)
{
	damage = _equipment1 + _equipment2;
}

void Player::SetHP(int _value)
{
	hp = _value;
}

// Function to add equipment to the player's inventory, allowing for future management and usage of equipment items.
void Player::SendToInventory(Equipment* _equipment)
{
	equipmentInventory.push_back(*_equipment);
}

void Player::MovePlayer(float _dt, int _numberMove, sf::View& _view, sf::Vector2f _case1, sf::Vector2f _case2)
{
	int currentCase = GetCaseIndex();
	int nextCase = GetCaseIndex() + 1;

	MoveTimerIncremente(_dt);

	float distX = _case2.x - _case1.x;
	float distY = _case2.y - _case1.y;

	float dist = sqrt(distX * distX - distY * distY);

	float angle = atan2f(distY, distX);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))
	{
		if (GetMoveTimer() > 0.5f)
		{
			SetIsMoving(true);
		}

		SetMoveTimer(0.0f);
	}

	if (GetIsMoving())
	{
		SetCurrentState(WALK);

		GetAnimation().GetSprite().move({ (distX / 50), (distY / 50) });

		if (GetAnimation().GetSprite().getPosition().x < _case2.x)
		{
			SetCaseIndex(nextCase);
			GetAnimation().GetSprite().setPosition(_case2);
			SetCurrentState(IDLE);

			if (numberMove == 0)
			{
				cout << "test" << endl;
				SetIsMoving(false);
			}
			else
			{
				numberMove--;
			}

		}
		else
		{
			_view.setCenter(_case2);
		}

	}

	if(numberMove == 0 && GetIsMoving())
	{ 
		numberMove = _numberMove;
	}

	Update(_dt, _case2);
}