#include "CombatScene.hpp"

//Entirely Made by Kilian others than the cursor thingy

//It isn't clean since its only temporary to see if it works
//I'll make it clean tonight
static void CenterOrigin(sf::Sprite& sprite)
{
	sf::Vector2f size(sprite.getTexture().getSize());
	sprite.setOrigin(size / 2.f);
}

CombatScene::CombatScene()
	: backgroundTexture("Assets/CombatScene/SkyBackground.png")
	, backgroundSprite(backgroundTexture)
	, backgroundSprite2(backgroundTexture)
	, wallTexture("Assets/CombatScene/ChinaWall.png")
	, wallSprite(wallTexture)
	, shadowTexture("Assets/CombatScene/SingleShadow.png")
	, shadowSprite(shadowTexture)
	, ActionBlockTexture("Assets/UI/Action_Icon_Block.png")
	, ActionBlockSprite(ActionBlockTexture)
	, ActionAttackTexture("Assets/UI/Action_Icon_Attack.png")
	, ActionAttackSprite(ActionAttackTexture)
	, ActionDoubleAttackTexture("Assets/UI/Action_Icon_Attack2.png")
	, ActionDoubleAttackSprite(ActionDoubleAttackTexture)
	, ActionBlockAttackTexture("Assets/UI/Action_Icon_AttackBlock.png")
	, ActionBlockAttackSprite(ActionBlockAttackTexture)
	, ActionCurseTexture("Assets/UI/Action_Icon_Curse.png")
	, ActionCurseSprite(ActionCurseTexture)



{
	CenterOrigin(shadowSprite);
	CenterOrigin(wallSprite);
	CenterOrigin(ActionBlockSprite);
	CenterOrigin(ActionAttackSprite);
	CenterOrigin(ActionDoubleAttackSprite);
	CenterOrigin(ActionBlockAttackSprite);
	CenterOrigin(ActionCurseSprite);

	currentSequence = PLAYER_ROLL;
}

CombatScene::~CombatScene()
{
}

sf::Vector2f CombatScene::ImageToWorld(sf::Vector2f _pixel)
{
	return wallSprite.getTransform().transformPoint(_pixel);
}

void CombatScene::SetShadowsPosition()
{
	enemySpawns.clear();

	enemySpawns.push_back(ImageToWorld({ 317.f, 161.f }));
	enemySpawns.push_back(ImageToWorld({ 345.f, 135.f }));
	enemySpawns.push_back(ImageToWorld({ 365.f, 161.f }));
	enemySpawns.push_back(ImageToWorld({ 394.f, 145.f }));
}
void CombatScene::StartCombat(const std::vector<EnemyClass>& _enemies, Cursor& _cursor)
{
	enemies.clear();
	enemyDiceValues.clear();

	for (const EnemyClass& enemy : _enemies)
	{
		SendEnemyToCombat(enemy);
	}

	_cursor.SetWhoIsLock(0);
	timer = 0.f;
	timerCursor = 0.f;
	playerDiceRolled = false;
	victoryReached = false;
	currentSequence = PLAYER_ROLL;
}

void CombatScene::EndCombat(Player& _player)
{
	_player.SetCurrentState(IDLE_PLAYER);
	_player.GetAnimation().SetTotalFrame(4);
	_player.GetAnimation().SetCurrentFrame(0);
	_player.GetAnimation().GetSprite().setScale({ -1.f, 1.f });

	enemyDiceValues.clear();
	victoryReached = false;
}
void CombatScene::SendEnemyToCombat(EnemyClass _enemy)
{
	if (enemies.size() < 4)
	{
		enemies.push_back(_enemy);
	}
	else
	{
		std::cout << "Error: Maximum enemies reached. Cannot add more enemies to combat." << std::endl;
	}
}

void CombatScene::setPosition(sf::Vector2f _position)
{
	wallSprite.setPosition(_position);
	skyOrigin = _position - sf::Vector2f(240.f, 135.f);
	playerSpawn = ImageToWorld({ 125.f, 150.f });

	SetShadowsPosition();
}

void CombatScene::RollEnemyDices()
{

	enemyDiceValues.clear();
	for (unsigned i = 0; i < enemies.size(); i++)
	{
		int random = (rand() % 6) + 1;
		enemyDiceValues.push_back(random);
	}
}

void CombatScene::DrawEnemyDice(sf::RenderWindow& _window, Dice& _dice, unsigned _index, int _value, sf::Vector2f _position)
{
	sf::Sprite face = _dice.GetAnimation().GetSprite();

	int width = _dice.GetAnimation().GetFrameWidth();
	int height = _dice.GetAnimation().GetFrameHeight();

	int state = 0;
	int frame = 0;

	if (timer < enemyRollDuration)
	{
		state = 1;
		frame = ((int)(timer * diceFrameRate) + (int)_index) % 3;
	}
	else
	{
		state = _value + 1;
		frame = std::min((int)((timer - enemyRollDuration) * diceFrameRate), 2);
	}

	face.setTextureRect(sf::IntRect({ frame * width, state * height }, { width, height }));
	face.setPosition(_position);
	_window.draw(face);
}

void CombatScene::Update(sf::RenderWindow& _window, float _dt, Player& _player, Dice& _dice, Dice& _dice2, Cursor& _cursor, InventoryManager& _inventoryManager)
{
	float skyWidth = (float)backgroundTexture.getSize().x;
	skyOffset = fmodf(skyOffset + skySpeed * _dt, skyWidth);
	backgroundSprite.setPosition({ skyOrigin.x - skyOffset, skyOrigin.y });
	backgroundSprite2.setPosition({ skyOrigin.x - skyOffset + skyWidth, skyOrigin.y });

	//Player and enemies stop Attack annimation

	if (_player.GetAnimation().GetCurrentFrame() == _player.GetAnimation().GetTotalFrame() - 1 && _player.GetAnimation().GetCurrentState() == ATTACK_PLAYER)
	{
		_player.SetCurrentState(IDLE_PLAYER);
		_player.GetAnimation().SetTotalFrame(4);
		_player.GetAnimation().SetCurrentFrame(0);
	}




	_cursor.SetActiveOrNot(true);
	if (enemies.empty() && currentSequence != VICTORY)
	{
		currentSequence = VICTORY;
		timer = 0.f;
	}
	for (unsigned i = 0; i < enemies.size(); )
	{
		enemies[i].GetAnimation().GetSprite().setOrigin(sf::Vector2f(enemies[i].GetAnimation().GetFrameWidth() / 2.f, enemies[i].GetAnimation().GetFrameHeight()));
		enemies[i].GetAnimation().GetSprite().setScale(sf::Vector2f(-1.f, 1.f));
		enemies[i].Update(_dt, currentSequence);

		if (enemies[i].GetAnimation().GetCurrentFrame() == enemies[i].GetAnimation().GetTotalFrame() - 1 && enemies[i].GetAnimation().GetCurrentState() == ATTACK_ENEMY)
		{
			enemies[i].SetCurrentState(IDLE_ENEMY);
			enemies[i].GetAnimation().SetTotalFrame(4);
			enemies[i].GetAnimation().SetCurrentFrame(0);
		}
		if (enemies[i].GetEnemyDead())
		{
			enemies.erase(enemies.begin() + i);
			if (i < enemyDiceValues.size())
			{
				enemyDiceValues.erase(enemyDiceValues.begin() + i);
			}
		}
		else
		{
			i++;
		}
	}
	if (!enemies.empty() && (unsigned)_cursor.GetWhoIsLock() >= enemies.size())
	{
		_cursor.SetWhoIsLock(enemies.size() - 1);
	}
	_player.GetAnimation().GetSprite().setScale(sf::Vector2f(1.f, 1.f));
	_player.GetAnimation().GetSprite().setPosition(playerSpawn);

	switch (currentSequence)
	{
	case PLAYER_ROLL:
		timerCursor += _dt;
		_dice.GetAnimation().GetSprite().setPosition({ playerSpawn.x + 20.f, playerSpawn.y - 70.f });
		_dice.DisplayDiceValue(_dt, (KEY(KEY_CHOICE::Space)));
		_dice2.GetAnimation().GetSprite().setPosition({ playerSpawn.x - 20.f, playerSpawn.y - 70.f });
		_dice2.DisplayDiceValue(_dt, (KEY(KEY_CHOICE::Space)));



		if (!enemies.empty() && timerCursor > 0.2)
		{
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
			{
				_cursor.SetWhoIsLock((_cursor.GetWhoIsLock() - 1) % enemies.size());
				timerCursor = 0.f;
			}
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
			{
				_cursor.SetWhoIsLock((_cursor.GetWhoIsLock() + 1) % enemies.size());
				timerCursor = 0.f;
			}

		}
		if (_dice.GetPlayAnimationState() && _dice2.GetPlayAnimationState())
		{
			playerDiceRolled = true;
			timer = 0.f;
		}
		else if (playerDiceRolled)
		{
			timer += _dt;

			if (timer > resultDisplayDuration)
			{
				timer = 0.f;
				playerDiceRolled = false;
				RollEnemyDices();
				currentSequence = ENEMY_ROLL;
			}
		}
		break;

	case ENEMY_ROLL:
		_cursor.SetActiveOrNot(false);
		timer += _dt;

		if (timer > 3.5f)
		{
			timer = 0.f;
			currentSequence = ENEMY_PREPARATION;
		}
		break;

	case ENEMY_PREPARATION:
		timer += _dt;



		for (unsigned i = 0; i < enemies.size() && i < enemyDiceValues.size(); i++)
		{
			enemies[i].SetIsDoubleAttacking(false);
			enemies[i].SetIsBlockingAndAttacking(false);
			enemies[i].SetIsAttacking(false);
			enemies[i].SetIsBlocking(false);

			int action = enemies[i].actionList[enemyDiceValues[i] - 1];
			if (action == BLOCK)
			{
				enemies[i].SetIsBlocking(action == BLOCK);
			}
			else if (action == ATTACK)
			{
				enemies[i].SetIsAttacking(action == ATTACK);
			}
			else if (action == ATTACK_DOUBLE)
			{
				enemies[i].SetIsDoubleAttacking(action == ATTACK_DOUBLE);
			}
			else if (action == BLOCK_ATTACK)
			{
				enemies[i].SetIsBlockingAndAttacking(action == BLOCK_ATTACK);

			}

		}
		if (timer > 1.f)
		{

			timer = 0.f;
			currentSequence = PLAYER_ACTION;

		}

		break;

	case PLAYER_ACTION:
	{
		timer += _dt;

		int tempDamage = 0;
		int blockPointTemp = 0;
		int counterDamageTemp = 0;
		equipmentsInCombat = _inventoryManager.EquipmentAtCol(_dice.GetValue());
		equipmentsInCombat2 = _inventoryManager.EquipmentAtCol(_dice2.GetValue());

		for (unsigned i = 0; i < equipmentsInCombat.size(); i++)
		{
			EquipmentName nameTemp = equipmentsInCombat[i]->GetName();

			switch (nameTemp)
			{
			case SWORD:
			case SCIMITAR:
			case DAGGER:
			case SPEAR:
			case AXE:
			case MULTISPELL:
			case MONOSPELL:
				tempDamage += equipmentsInCombat[i]->GetMainDamage();
				tempDamage += equipmentsInCombat[i]->GetSecondDamage();
				blockPointTemp += equipmentsInCombat[i]->GetBlockPoint();
				break;
			case HELMET:
			case CHESTPLATE:
			case SHIELD:
			case SPIKE_SHIELD:
				blockPointTemp += equipmentsInCombat[i]->GetBlockPoint();
				counterDamageTemp += equipmentsInCombat[i]->GetCounterDamage();
				break;
			default:
				break;
			}
		}

		for (unsigned i = 0; i < equipmentsInCombat2.size(); i++)
		{
			EquipmentName nameTemp = equipmentsInCombat2[i]->GetName();

			

			switch (nameTemp)
			{
			case SWORD:
			case SCIMITAR:
			case DAGGER:
			case SPEAR:
			case AXE:
			case MULTISPELL:
			case MONOSPELL:
				tempDamage += equipmentsInCombat2[i]->GetMainDamage();
				tempDamage += equipmentsInCombat2[i]->GetSecondDamage();
				blockPointTemp += equipmentsInCombat2[i]->GetBlockPoint();
				break;
			case HELMET:
			case CHESTPLATE:
			case SHIELD:
			case SPIKE_SHIELD:
				blockPointTemp += equipmentsInCombat2[i]->GetBlockPoint();
				counterDamageTemp += equipmentsInCombat2[i]->GetCounterDamage();
				break;
			default:
				break;
			}
		}



		_player.SetBlockPoint(blockPointTemp);


		if (timer > 1.5f)
		{
			if (tempDamage > 0)
			{
				_player.SetCurrentState(ATTACK_PLAYER);
				_player.GetAnimation().SetTotalFrame(8);

			}

			timer = 0.f;
			currentSequence = ENEMY_ACTION;

			if (!enemies.empty())
			{
				enemies[_cursor.GetWhoIsLock()].TakeOffHp(tempDamage);
			}

		}
		break;
	}

	case ENEMY_ACTION:
		for (unsigned i = 0; i < enemies.size() && i < enemyDiceValues.size(); i++)
		{

			int action = enemies[i].actionList[enemyDiceValues[i] - 1];
			if (action == ATTACK)
			{
				enemies[i].SetCurrentState(ATTACK_ENEMY);
				enemies[i].GetAnimation().SetTotalFrame(5);

				if (enemies[i].type == ENRAGED_RAT)
				{
					enemies[i].GetAnimation().SetTotalFrame(4);

				}
				_player.TakeDamage(enemies[i].GetDamage());
			}
			else if (action == ATTACK_DOUBLE)
			{
				enemies[i].SetCurrentState(ATTACK_ENEMY);

				if (enemies[i].type == ENRAGED_RAT)
				{
					enemies[i].GetAnimation().SetTotalFrame(4);

				}
				_player.TakeDamage(enemies[i].GetDamage());
				_player.TakeDamage(enemies[i].GetDamage());
			}


		}

		if (_player.isAlive)
		{
			currentSequence = PLAYER_ROLL;
		}

		break;
	case VICTORY:
		_cursor.SetActiveOrNot(false);
		timer += _dt;

		if (timer > victoryDuration)
		{
			victoryReached = true;
			_player.GetAnimation().GetSprite().setScale({ 1.f, 1.f });

		}
		break;
	default:
		break;
	}

}

void CombatScene::Draw(sf::RenderWindow& _window, Player& _player, Dice& _dice, Dice& _dice2, Cursor& _cursor)
{
	_window.draw(backgroundSprite);
	_window.draw(backgroundSprite2);
	_window.draw(wallSprite);




	for (unsigned i = 0; i < enemies.size(); i++)
	{
		shadowSprite.setPosition(enemySpawns[i]);
		_window.draw(shadowSprite);
	}

	for (unsigned i = 0; i < enemies.size(); i++)
	{
		sf::FloatRect bounds = enemies[i].GetAnimation().GetSprite().getGlobalBounds();
		int frameWidth = enemies[i].GetAnimation().GetFrameWidth();

		enemies[i].GetAnimation().GetSprite().setPosition(sf::Vector2f(enemySpawns[i].x, enemySpawns[i].y));

		if (enemies[i].type == ENRAGED_RAT)
		{
			enemies[i].GetAnimation().GetSprite().setPosition(sf::Vector2f(enemySpawns[i].x + frameWidth / 7, enemySpawns[i].y));
		}
		_window.draw(enemies[i].GetAnimation().GetSprite());
		if (_cursor.GetWhoIsLock() > enemies.size() && !enemies.empty())
		{
			_cursor.SetWhoIsLock(enemies.size() - 1);
		}

		if (!enemies.empty())
		{
			sf::Vector2f target = enemySpawns[_cursor.GetWhoIsLock()];
			_cursor.GetAnimation().GetSprite().setPosition({ target.x, target.y - 70.f });
			if (enemies[_cursor.GetWhoIsLock()].type == ENRAGED_RAT)
			{
				target.x += enemies[_cursor.GetWhoIsLock()].GetAnimation().GetFrameWidth() / 7;
			}

		}
	}

	shadowSprite.setPosition(playerSpawn);
	_window.draw(shadowSprite);

	switch (currentSequence)
	{
	case PLAYER_ROLL:
		_window.draw(_dice.GetAnimation().GetSprite());
		_window.draw(_dice2.GetAnimation().GetSprite());
		break;

	case ENEMY_ROLL:
		for (unsigned i = 0; i < enemies.size() && i < enemyDiceValues.size(); i++)
		{
			DrawEnemyDice(_window, _dice, i, enemyDiceValues[i], { enemySpawns[i].x, enemySpawns[i].y - 70.f });
		}
		break;

	case ENEMY_PREPARATION:
	case PLAYER_ACTION:
		for (unsigned i = 0; i < enemies.size(); i++)
		{
			sf::FloatRect bounds = enemies[i].GetAnimation().GetSprite().getGlobalBounds();
			if (enemies[i].GetIsBlocking())
			{
				ActionBlockSprite.setPosition(sf::Vector2f(enemySpawns[i].x, enemySpawns[i].y - bounds.size.y / 2));
				_window.draw(ActionBlockSprite);
			}
			if (enemies[i].GetIsAttacking())
			{
				ActionAttackSprite.setPosition(sf::Vector2f(enemySpawns[i].x, enemySpawns[i].y - bounds.size.y / 2));
				_window.draw(ActionAttackSprite);
			}
			if (enemies[i].GetIsBlockingAndAttacking())
			{
				ActionBlockAttackSprite.setPosition(sf::Vector2f(enemySpawns[i].x, enemySpawns[i].y - bounds.size.y / 2));
				_window.draw(ActionBlockAttackSprite);
			}
			if (enemies[i].GetIsDoubleAttacking())
			{
				ActionDoubleAttackSprite.setPosition(sf::Vector2f(enemySpawns[i].x, enemySpawns[i].y - bounds.size.y / 2));
				_window.draw(ActionDoubleAttackSprite);
			}
			if (enemies[i].GetIsCursing())
			{
				ActionCurseSprite.setPosition(sf::Vector2f(enemySpawns[i].x, enemySpawns[i].y - bounds.size.y / 2));
				_window.draw(ActionCurseSprite);
			}
		}

		break;
	case ENEMY_ACTION:

		break;
	default:
		break;
	}
	_cursor.GetAnimation().GetSprite().setOrigin({
		_cursor.GetAnimation().GetFrameWidth() / 2.f,
		_cursor.GetAnimation().GetFrameHeight() / 2.f });

	if (_cursor.Show)
	{
		_cursor.Draw(_window);
	}
}