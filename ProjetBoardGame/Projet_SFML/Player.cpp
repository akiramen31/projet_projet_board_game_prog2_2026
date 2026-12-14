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

PotionManager* Player::potionManager = nullptr;
sf::Vector2f PotionManager::basePosition = sf::Vector2f(0.f,0.f);

PotionManager::PotionManager() : potionEmptyTexture("Assets/Ui/Empty_Potion_icon_placeholder.png"), potionFilledTexture("Assets/Ui/Filled_Potion_Icon_Placeholder.png"), potionSprite(potionFilledTexture)
{
	potionSprite.setScale(sf::Vector2f(0.9f, 0.9f));
}

void PotionManager::LoadPotion()
{
	PotionManager::basePosition = sf::Vector2f((SCREEN_WIDTH * 2.5f) - 55, (SCREEN_HEIGHT * 0.5f) + 16);
	Potion healthPotion = Potion{ 0.3f, false, potionSprite };
	for (int i = 0; i < MAX_POTION; i++)
	{
		potionInventory.push_back(healthPotion);
	}
	for (int i = 0; i < potionInventory.size(); i++)
	{
		potionInventory[i].potionSprite.setPosition(sf::Vector2f(basePosition.x, basePosition.y + (i * 30)));
	}
}

sf::Sprite PotionManager::GetSprite()
{
	return potionSprite;
}

void PotionManager::Update(float _dt)
{

}

void PotionManager::Draw(sf::RenderWindow& _window)
{
	for (int i = 0; i < MAX_POTION; i++)
	{
		_window.draw(potionInventory[i].potionSprite);
	}
}

PotionManager::~PotionManager()
{}

Player::Player(int _HP, int _Damage, AnimationManager _animation, string _pathBattleScene) : playerSpriteAnimation(_animation)
{
	static PotionManager tempPotionManager = PotionManager();
	// Base stats of the player
	hp = _HP;
	maxHP = _HP;
	damage = _Damage;
	blockPoint = 0;
	Player::LoadPotionManagerLink(&tempPotionManager);

	// Adding 2 potions to the player's inventory at the creation of the player, each potion restores 30% of the player's maximum health



	playerSpriteAnimation.UpdateAnimation(0.00001f);
	sf::Vector2f playerSize = playerSpriteAnimation.GetSprite().getGlobalBounds().size;
	playerSpriteAnimation.GetSprite().setOrigin({ playerSize.x / 2 , playerSize.y });



}
void Player::LoadPotionManagerLink(PotionManager* _potionmanager)
{
	Player::potionManager = _potionmanager;
}

void Player::AddPotion()
{
	if (potionManager->potionInventory.size() >= MAX_POTION)
	{
		AddCoins(300);
	}
	else
	{
		Potion healthPotion = Potion{ 0.3f, false, potionManager->GetSprite() };
		potionManager->potionInventory.push_back(healthPotion);
	}
}

void Player::LoosePotion()
{
	if (potionManager->potionInventory.size() > 0)
	{
		potionManager->potionInventory.erase(potionManager->potionInventory.end() + potionManager->potionInventory.size() - 1);
	}
	else
	{
		LooseCoins(200);
	}
}

void Player::FillPotion(bool _allPotion)
{
	if (potionManager->potionInventory.size() > 0)
	{
		for (unsigned int i = 0; i < potionManager->potionInventory.size(); i++)
		{
			if (potionManager->potionInventory[i].isEmpty)
			{
				potionManager->potionInventory[i].isEmpty = false;
			}
			if (!_allPotion)
			{
				return;
			}
		}
	}
}

void Player::EmptyPotion()
{
	if (potionManager->potionInventory.size() > 0)
	{
		for (unsigned int i = potionManager->potionInventory.size(); i > 0; i--)
		{
			if (potionManager->potionInventory[i].isEmpty)
			{
				potionManager->potionInventory[i].isEmpty = true;
				return;
			}
			
		}
	}
}

Player::~Player()
{}

void Player::Draw(sf::RenderWindow& _window)
{
	_window.draw(playerSpriteAnimation.GetSprite());
}


void Player::MovePlayer(float _dt, int _numberMove, sf::View& _view, int _case1, std::map<int, Cell>& _m_board, bool _diceThrow)
{
	numberMove = _numberMove;
	int currentCase = GetCaseIndex();
	int nextCase = currentCase + _numberMove;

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


	if (GetIsMoving())
	{
		float speed = PLAYER_SPEED;

		if (numberMove > 3)
		{
			speed -= numberMove;
		}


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


			if (posPlayer.x > _m_board[nextCase].position.x + MARGE)
			{
				sprite.move({ distX / (speed * numberMove), distY / (speed * numberMove) });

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
		else if (currentCase < 10 && nextCase >= 10)
		{
			float tempDistX = _m_board[10].position.x - _m_board[_case1].position.x;
			float tempDistY = _m_board[10].position.y - _m_board[_case1].position.y;


			if (posPlayer.x > _m_board[10].position.x && !fountainTravel)
			{
				//SetCurrentState(WALK);
				sprite.move({ tempDistX / (speed * (10 - currentCase)), tempDistY / (speed * (10 - currentCase)) });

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
					sprite.move({ tempDistX / (speed * (nextCase - 10)), tempDistY / (speed * (nextCase - 10)) });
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
		else if (GetCase10Travel() && !GetCase20Travel() && nextCase >= 20)
		{

			float tempDistX = _m_board[20].position.x - _m_board[currentCase].position.x;
			float tempDistY = _m_board[20].position.y - _m_board[currentCase].position.y;

			if (posPlayer.x < _m_board[20].position.x)
			{
				//SetCurrentState(WALK);
				sprite.move({ tempDistX / (speed * (20 - currentCase)), tempDistY / (speed * (20 - currentCase)) });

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


			if (posPlayer.x < _m_board[nextCase].position.x - MARGE)
			{
				sprite.move({ distX / (speed * numberMove), distY / (speed * numberMove) });
			}
			else
			{
				stepCount += _numberMove;
				sprite.setPosition(_m_board[nextCase].position);
				SetCaseIndex(nextCase);
				SetIsMoving(false);

			}

		}
		else if (!GetCase30Travel() && nextCase >= 30)
		{
			float tempDistX = _m_board[30].position.x - _m_board[currentCase].position.x;
			float tempDistY = _m_board[30].position.y - _m_board[currentCase].position.y;

			if (!isInBlackSmith)
			{

				if (posPlayer.x < _m_board[30].position.x)
				{
					sprite.move({ tempDistX / (speed * (30 - currentCase)), tempDistY / (speed * (30 - currentCase)) });
				}
				else if (posPlayer.x >= _m_board[30].position.x)
				{
					stepCount += (30 - currentCase);

					numberMove = nextCase - 30;
					Case30TravelConfirm(true);
					sprite.setPosition(_m_board[30].position);
					SetCaseIndex(30);
					SetIsMoving(false);
					isInBlackSmith = true;
				}
			}


		}
		else if (GetCase30Travel() && nextCase >= 40)
		{
			nextCase = 0;

			float tempDistX = _m_board[nextCase].position.x - _m_board[currentCase].position.x;
			float tempDistY = _m_board[nextCase].position.y - _m_board[currentCase].position.y;

			if (posPlayer.x > _m_board[nextCase].position.x)
			{
				sprite.move({ tempDistX / (speed * (40 - currentCase)), tempDistY / (speed * (40 - currentCase)) });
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
		SetCurrentState(IDLE_PLAYER);
	}
	_view.setCenter(playerSpriteAnimation.GetSprite().getPosition());



}


void Player::Update(float _dt, Dice& _dice, sf::View& _playerView, map<int, Cell>& _m_board, int scene)
{
	switch (scene)
	{
	case Game::IN_BOARD:

		MovePlayer(_dt, _dice.GetValue()/*_dice.GetDiceValue(_dice.GetAnimation().GetCurrentFrame())*/, _playerView, GetCaseIndex(), _m_board, !_dice.GetPlayAnimationState());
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
	// added this to don't waste potion
	if (hp != maxHP)
	{
		for (unsigned int i = 0; i < potionManager->potionInventory.size(); i++)
		{
			if (!potionManager->potionInventory[i].isEmpty)
			{
				SetHP((int)(hp + (maxHP * potionManager->potionInventory[i].HealthRatio)));
				if (hp > maxHP)
				{
					hp = maxHP;
				}
				potionManager->potionInventory[i].isEmpty = true;
				return;
			}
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

//Made by Loris


//////////////////////////