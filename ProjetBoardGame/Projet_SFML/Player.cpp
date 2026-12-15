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
sf::Vector2f PotionManager::basePosition = sf::Vector2f(0.f, 0.f);

PotionManager::PotionManager() : potionTexture("Assets/Ui/Baseinventory_Potion_spriteSheet.png"), potionSprite(potionTexture)
{
	potionSprite.setTextureRect({ { 38, 0 },{ 38, 38 } });
}

void PotionManager::LoadPotion()
{
	PotionManager::basePosition = sf::Vector2f((SCREEN_WIDTH * 2.5f) - 55, (SCREEN_HEIGHT * 0.5f) + 12);
	Potion healthPotion = Potion{ 0.3f, false, false, potionSprite };
	for (int i = 0; i < MAX_POTION; i++)
	{
		potionInventory.push_back(healthPotion);
		potionInventory[i].potionSprite.setPosition(sf::Vector2f(basePosition.x, basePosition.y + (i * 39)));
	}
	potionInventory[1].isEmpty = true;
}

sf::Sprite PotionManager::GetSprite()
{
	return potionSprite;
}

void PotionManager::Update()
{
}

void PotionManager::Draw(sf::RenderWindow& _window)
{
	for (int i = 0; i < activePotion; i++)
	{
		if (potionInventory[i].isEmpty)
		{
			if (potionInventory[i].isHovered)
			{
				potionInventory[i].potionSprite.setTextureRect({ { 76, 38 },{ 38, 38 } });
			}
			else
			{
				potionInventory[i].potionSprite.setTextureRect({ { 76, 0 },{ 38, 38 } });
			}
		}
		else
		{
			if (potionInventory[i].isHovered)
			{
				potionInventory[i].potionSprite.setTextureRect({ { 38, 38 },{ 38, 38 } });
			}
			else
			{
				potionInventory[i].potionSprite.setTextureRect({ { 38, 0 },{ 38, 38 } });
			}
		}
		_window.draw(potionInventory[i].potionSprite);
	}
	for (int i = activePotion; i < potionInventory.size(); i++)
	{
		if (potionInventory[i].isHovered)
		{
			potionInventory[i].potionSprite.setTextureRect({ { 0, 38 },{ 38, 38 } });
		}
		else
		{
			potionInventory[i].potionSprite.setTextureRect({ { 0, 0 },{ 38, 38 } });

		}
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
	if (potionManager->activePotion >= MAX_POTION)
	{
		AddCoins(300);
	}
	else
	{
		potionManager->activePotion += 1;
		potionManager->potionInventory[potionManager->activePotion - 1].isEmpty = false;
	}
}

void Player::LoosePotion()
{
	if (potionManager->activePotion > 0)
	{
		potionManager->potionInventory[potionManager->activePotion - 1].isEmpty = true;
		potionManager->activePotion -= 1;
	}
	else
	{
		LooseCoins(200);
	}
}

void Player::FillPotion(bool _allPotion)
{
	bool potionFilled = false;
	if (potionManager->activePotion > 0)
	{
		for (unsigned int i = 0; i < potionManager->activePotion; i++)
		{
			if (potionManager->potionInventory[i].isEmpty)
			{
				potionManager->potionInventory[i].isEmpty = false;
				potionFilled = true;
			}
			if (!_allPotion && potionFilled)
			{
				return;
			}
		}
	}
}

void Player::EmptyPotion()
{
	if (potionManager->activePotion > 0)
	{
		for (unsigned int i = potionManager->activePotion; i > 0; i--)
		{
			if (!potionManager->potionInventory[(i - 1)].isEmpty)
			{
				potionManager->potionInventory[(i - 1)].isEmpty = true;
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


			if (posPlayer.x > _m_board[10].position.x && !marketTravel)
			{
				//SetCurrentState(WALK);
				sprite.move({ tempDistX / (speed * (10 - currentCase)), tempDistY / (speed * (10 - currentCase)) });

			}
			else
			{
				marketTravel = true;
			}


			if (marketTravel)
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
				semiTurnCount++;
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
			//}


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
			else
			{
				stepCount += 40 - currentCase;
				semiTurnCount++;
				sprite.setPosition(_m_board[nextCase].position);
				SetIsMoving(false);
				SetCaseIndex(nextCase);

				Case10TravelConfirm(false);
				Case20TravelConfirm(false);
				Case30TravelConfirm(false);
				marketTravel = false;
			}
		}
	}
	else
	{
		SetCurrentState(IDLE_PLAYER);
	}



	_view.setCenter(playerSpriteAnimation.GetSprite().getPosition());

}


void Player::Update(float _dt, Dice& _dice, sf::View& _playerView, map<int, Cell>& _m_board, int scene, sf::RenderWindow& _window)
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


	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P) && !isKeyPPressed)
	{
		Player::FillPotion(false);
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::O) && !isKeyOPressed)
	{
		Player::EmptyPotion();
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::K) && !isKeyKPressed)
	{
		Player::AddPotion();
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L) && !isKeyLPressed)
	{
		Player::LoosePotion();
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::P))
	{
		isKeyPPressed = true;
	}
	else
	{
		isKeyPPressed = false;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::O))
	{
		isKeyOPressed = true;
	}
	else
	{
		isKeyOPressed = false;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::K))
	{
		isKeyKPressed = true;
	}
	else
	{
		isKeyKPressed = false;
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L))
	{
		isKeyLPressed = true;
	}
	else
	{
		isKeyLPressed = false;
	}
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
	{
		isMousePressed = true;
	}
	else
	{
		isMousePressed = false;
	}
}

void Player::Update(sf::RenderWindow& _window)
{
	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);

	for (int i = 0; i < potionManager->potionInventory.size(); i++)
	{
		if (potionManager->potionInventory[i].potionSprite.getGlobalBounds().contains(worldPos))
		{
			potionManager->potionInventory[i].isHovered = true;
		}
		else if (potionManager->potionInventory[i].isHovered)
		{
			potionManager->potionInventory[i].isHovered = false;
		}
		if (potionManager->potionInventory[i].potionSprite.getGlobalBounds().contains(worldPos) && !potionManager->potionInventory[i].isEmpty && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
		{
			UsePotion(i);
		}
	}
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
void Player::UsePotion(int _index)
{
	// added this to don't waste potion
	if (hp != maxHP)
	{
		if (!potionManager->potionInventory[_index].isEmpty)
		{
			SetHP((int)(hp + (maxHP * potionManager->potionInventory[_index].HealthRatio)));
			if (hp > maxHP)
			{
				SetHP((int)(hp + (maxHP * potionManager->potionInventory[i].HealthRatio)));
				if (hp > maxHP)
				{
					hp = maxHP;
				}
				potionManager->potionInventory[i].isEmpty = true;
				return;
			}
			potionManager->potionInventory[_index].isEmpty = true;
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