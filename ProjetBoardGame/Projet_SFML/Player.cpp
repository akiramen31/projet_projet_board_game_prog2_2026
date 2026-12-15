// Biggest part made by : Kilian
//
// Modification by : Loris
//	- modification : Move and animation
//
// Modification by : Akira
//	- modification : Malediction and dice
// 
//
#include "Player.hpp"

Player::Player(int _HP, int _Damage, AnimationManager _animation, string _pathBattleScene) : playerSpriteAnimation(_animation)
{
	// Base stats of the player
	hp = _HP;
	maxHP = _HP;
	damage = _Damage;
	blockPoint = 0;

	// Adding 2 potions to the player's inventory at the creation of the player, each potion restores 30% of the player's maximum health
	for (int i = 0; i < 2; i++)
	{
		Potion healthPotion;
		potionInventory.push_back(healthPotion);
	}



	playerSpriteAnimation.UpdateAnimation(0.00001f);
	sf::Vector2f playerSize = playerSpriteAnimation.GetSprite().getGlobalBounds().size;
	playerSpriteAnimation.GetSprite().setOrigin({ playerSize.x / 2 , playerSize.y });



}


Player::~Player()
{
}

void Player::Draw(sf::RenderWindow& _window)
{
	_window.draw(playerSpriteAnimation.GetSprite());
}


void Player::MovePlayer(float _dt, int _numberMove, sf::View& _view, int _case1, std::map<int, Cell>& _m_board, bool _diceThrow)
{
	numberMove = _numberMove;
	int currentCell = GetCaseIndex();

	if (currentCell > 39)
	{
		cout << "currentCell = 40" << endl;
		currentCell = 0;
	}

	moveTimer += _dt;

	if (_diceThrow)
	{

		if (GetMoveTimer() > 0.5f)
		{
			SetIsMoving(true);
			SetCurrentState(WALK_PLAYER);
		}

		SetMoveTimer(0.0f);
	}

	float scaleX = 1;

	if (currentCell > 30 || currentCell < 10)
	{
		scaleX = -1;
	}
	else if (currentCell > 10 && currentCell < 30)
	{
		scaleX = 1;
	}

	playerSpriteAnimation.GetSprite().setScale({ scaleX, 1 });


	if (GetIsMoving())
	{
		float speed = PLAYER_SPEED;

		if (numberMove > 3)
		{
			speed -= numberMove;
		}

		float distXInterCell;
		float distYInterCell;

		if (currentCell <= 38)
		{
			distXInterCell = _m_board[currentCell].position.x - _m_board[currentCell + 1].position.x;
			distYInterCell = _m_board[currentCell].position.y - _m_board[currentCell + 1].position.y;
		}
		else if (currentCell == 39)
		{
			distXInterCell = _m_board[currentCell].position.x - _m_board[0].position.x;
			distYInterCell = _m_board[currentCell].position.y - _m_board[0].position.y;
		}

		if (numberMovePlayer < numberMove)
		{
			if (numberMoveInterCell < speed)
			{
				playerSpriteAnimation.GetSprite().move({ -distXInterCell / speed, -distYInterCell / speed });
				numberMoveInterCell++;
			}
			else
			{
				numberMovePlayer++;
				stepCount++;
				numberMoveInterCell = 0;

				if (currentCell < 39)
				{
					SetCaseIndex(currentCell + 1);
				}
				else
				{
					SetCaseIndex(0);
				}
			}


			if (!GetCase20Travel() && GetCaseIndex() == 20)
			{
				cout << "test cell 20" << endl;
				SetIsMoving(false);
				Case20TravelConfirm(true);
				semiTurnCount++;
				marketTravel = false;
				numberMovePlayer = 0;
			}

			if (!GetCase30Travel() && GetCaseIndex() == 30)
			{
				Case30TravelConfirm(true);
				SetIsMoving(false);
				numberMovePlayer = 0;
			}

			if (stepCount > 1 && GetCaseIndex() == 0 && !marketTravel)
			{

				marketTravel = true;
				Case10TravelConfirm(false);
				Case20TravelConfirm(false);
				Case30TravelConfirm(false);
				SetIsMoving(false);
				semiTurnCount++;
				numberMovePlayer = 0;
			}

		}
		else
		{
			numberMovePlayer = 0;
			SetIsMoving(false);
		}
	}
	else
	{
		playerSpriteAnimation.SetCurrentState(IDLE_PLAYER);
	}

	_view.setCenter(playerSpriteAnimation.GetSprite().getPosition());




}


void Player::Update(float _dt, Dice& _dice, sf::View& _playerView, map<int, Cell>& _m_board, int scene)
{
	//cout << semiTurnCount << endl;

	switch (scene)
	{
	case Game::IN_BOARD:
		MovePlayer(_dt, _dice.GetValue(), _playerView, GetCaseIndex(), _m_board, !_dice.GetPlayAnimationState());
		break;
	case Game::IN_BATTLE:

		break;
	default:
		break;
	}

	playerSpriteAnimation.UpdateAnimation(_dt);
}

// Baic getters and setters for the player's attributes, including health, damage, coins, and inventory management.
int Player::GetHP()
{
	return hp;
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
	int blockedDamage = _Damage - blockPoint;

	if (blockedDamage < 0)
	{
		_Damage = 0;
	}

	hp = hp - _Damage;

	if (hp < 0)
	{
		hp = 0;
	}
	else
	{
		hp = hp - _Damage;
		if (hp < 0)
		{
			hp = 0;
		}
	}
}

// Function to use a potion from the player's inventory, restoring health based on the potion's health ration
void Player::UsePotion()
{
	for (unsigned int i = 0; i < potionInventory.size(); i++)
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
	inCurrentCell = false;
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

//Made by Loris


//////////////////////////