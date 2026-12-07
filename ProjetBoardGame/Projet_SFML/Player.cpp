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
	playerSpriteAnimation.GetSprite().setOrigin({ playerSize.x / 2 , playerSize.y });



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

void Player::MovePlayer(float _dt, int _numberMove, sf::View& _view, int _case1, std::map<int, Cell>& _m_board)
{
	numberMove = _numberMove;
	int currentCase = GetCaseIndex();
	int nextCase = currentCase + _numberMove;

	moveTimer += _dt;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))
	{
		if (GetMoveTimer() > 0.5f)
		{
			SetIsMoving(true);
			SetCurrentState(WALK);
		}

		SetMoveTimer(0.0f);
	}

	cout << stepCount << endl;

	if (GetIsMoving())
	{
		float distX = _m_board[nextCase].position.x - _m_board[currentCase].position.x;
		float distY = _m_board[nextCase].position.y - _m_board[currentCase].position.y;

		float dist = sqrtf(distX * distX - distY * distY);

		sf::Sprite& sprite = playerSpriteAnimation.GetSprite();

		sf::Vector2f posPlayer = sprite.getPosition();

		if (currentCase < 10 && nextCase < 10 || GetCase30Travel() && nextCase < 40)
		{

			if (nextCase > 30)
			{
				sprite.setScale({ -1, 1 });
			}


			if (posPlayer.x > _m_board[nextCase].position.x)
			{
				sprite.move({ distX / (PLAYER_SPEED * numberMove), distY / (PLAYER_SPEED * numberMove) });
		
				//SetCurrentState(WALK);
			}
			else
			{
				stepCount += _numberMove;
				sprite.setPosition(_m_board[nextCase].position);
				SetCaseIndex(nextCase);
				SetIsMoving(false);
				//SetCurrentState(IDLE);
			}

		}
		else if (currentCase < 10 && nextCase > 10)
		{
			float tempDistX = _m_board[10].position.x - _m_board[_case1].position.x;
			float tempDistY = _m_board[10].position.y - _m_board[_case1].position.y;


			if (posPlayer.x > _m_board[10].position.x && !fountainTravel)
			{
				//SetCurrentState(WALK);
				sprite.move({ tempDistX / (PLAYER_SPEED * (10 - currentCase)), tempDistY / (PLAYER_SPEED * (10 - currentCase)) });
				
			}
			else
			{
				fountainTravel = true;
			}


			if (fountainTravel)
			{
				if (posPlayer.x <= _m_board[nextCase].position.x)
				{

					tempDistX = _m_board[nextCase].position.x - _m_board[10].position.x;
					tempDistY = _m_board[nextCase].position.y - _m_board[10].position.y;
					sprite.move({ tempDistX / (PLAYER_SPEED * (nextCase - 10)), tempDistY / (PLAYER_SPEED * (nextCase - 10)) });
					sprite.setScale({ 1, 1 });

				}
				else
				{
					Case10TravelConfirm(true);
					stepCount += (nextCase - currentCase);
					//SetCurrentState(IDLE);
					SetCaseIndex(nextCase);
					sprite.setPosition(_m_board[nextCase].position);
					SetIsMoving(false);
				}
			}

		}
		else if (GetCase10Travel() && !GetCase20Travel() && nextCase > 20)
		{

			float tempDistX = _m_board[20].position.x - _m_board[currentCase].position.x;
			float tempDistY = _m_board[20].position.y - _m_board[currentCase].position.y;

			if (posPlayer.x < _m_board[20].position.x)
			{
				//SetCurrentState(WALK);
				sprite.move({ tempDistX / (PLAYER_SPEED * (20 - currentCase)), tempDistY / (PLAYER_SPEED * (20 - currentCase)) });

			}
			else if (posPlayer.x >= _m_board[20].position.x && GetCaseIndex() != 20)
			{
				stepCount += (20 - currentCase);
				Case20TravelConfirm(true);
				SetIsMoving(false);
				SetCaseIndex(20);
				numberMove = (nextCase - 20);
			}
		

		}
		else if (GetCase20Travel() && !GetCase30Travel() && nextCase < 30 || (GetCase10Travel() && !GetCase20Travel() && nextCase < 20))
		{


			if (posPlayer.x < _m_board[nextCase].position.x)
			{
				sprite.move({ distX / (PLAYER_SPEED * numberMove), distY / (PLAYER_SPEED * numberMove) });
			}
			else
			{
				stepCount += _numberMove;
				sprite.setPosition(_m_board[nextCase].position);
				SetCaseIndex(nextCase);
				SetIsMoving(false);

			}

		}
		else if (!GetCase30Travel() && nextCase > 30)
		{
			float tempDistX = _m_board[30].position.x - _m_board[currentCase].position.x;
			float tempDistY = _m_board[30].position.y - _m_board[currentCase].position.y;
			//nextCase = 30;

			//if (!isForge)
			{

				if (posPlayer.x < _m_board[30].position.x)
				{
					sprite.move({ tempDistX / (PLAYER_SPEED * (30 - currentCase)), tempDistY / (PLAYER_SPEED * (30 - currentCase)) });
				}
				else if (posPlayer.x >= _m_board[30].position.x)
				{
					stepCount += (30 - currentCase);

					numberMove = nextCase - 30;
					Case30TravelConfirm(true);
					sprite.setPosition(_m_board[30].position);
					SetCaseIndex(30);
					SetIsMoving(false);
					isForge = true;
				}
			}
			

		}
		else if (GetCase30Travel() && nextCase > 40)
		{
			nextCase = 0;

			float tempDistX = _m_board[nextCase].position.x - _m_board[currentCase].position.x;
			float tempDistY = _m_board[nextCase].position.y - _m_board[currentCase].position.y;

			if (posPlayer.x > _m_board[nextCase].position.x)
			{
				sprite.move({ tempDistX / (PLAYER_SPEED * (40 - currentCase)), tempDistY / (PLAYER_SPEED * (40 - currentCase)) });
			}
			else //if (posPlayer.x >= _m_board[nextCase].position.x)
			{
				stepCount += 40 - currentCase;

				sprite.setPosition(_m_board[nextCase].position);
				SetIsMoving(false);
				SetCaseIndex(nextCase);

				Case10TravelConfirm(false);
				Case20TravelConfirm(false);
				Case30TravelConfirm(false);
				fountainTravel = false;
			}

		}


	}
	else
	{
		SetCurrentState(IDLE);
	}


	Update(_dt, playerSpriteAnimation.GetSprite().getPosition());

	_view.setCenter(playerSpriteAnimation.GetSprite().getPosition());


	//int currentCase = GetCaseIndex();
	//int nextCase = GetCaseIndex() + 1;

	//MoveTimerIncremente(_dt);

	////float distX = _case2.x - _case1.x;
	////float distY = _case2.y - _case1.y;

	//float dist = sqrt(distX * distX - distY * distY);

	//float angle = atan2f(distY, distX);



	//if (GetIsMoving())
	//{
	//	SetCurrentState(WALK);

	//	if()



	//	/*GetAnimation().GetSprite().move({ (distX / 50), (distY / 50) });

	//	if (GetAnimation().GetSprite().getPosition().x < _case2.x)
	//	{
	//		SetCaseIndex(nextCase);
	//		GetAnimation().GetSprite().setPosition(_case2);
	//		SetCurrentState(IDLE);

	//		if (numberMove == 0)
	//		{
	//			SetIsMoving(false);
	//		}
	//		else
	//		{
	//			numberMove--;
	//		}

	//	}
	//	else
	//	{
	//		_view.setCenter(_case2);
	//	}*/

	//}

	//if (numberMove == 0 && !GetIsMoving())
	//{
	//	numberMove = _numberMove;
	//}


	//cout << numberMove << endl;

	//Update(_dt, _case2);
}