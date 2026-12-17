#include "CombatScene.hpp"
#include "HitFlash.hpp"
//Entirely Made by Kilian others than the cursor thingy

//It isn't clean since its only temporary to see if it works
//I'll make it clean tonight

AnimationManager animWarrior = AnimationManager("Assets/Enemy/Sprite_Sheet_GoblinWarrior.png", sf::Vector2f(0, 0), 4, 2, 45, 52, IDLE_ENEMY, 0.15f, true, true);
AnimationManager animGoblinShaman = AnimationManager("Assets/Enemy/Sprite_Sheet_GoblinShaman.png", sf::Vector2f(0, 0), 4, 1, 40, 49, IDLE_ENEMY, 0.15f, true, true);
AnimationManager animRat = AnimationManager("Assets/Enemy/Sprite_Sheet_Rat.png", sf::Vector2f(0, 0), 4, 2, 102, 39, IDLE_ENEMY, 0.15f, true, true);
AnimationManager animBossKing = AnimationManager("Assets/Enemy/Sprite_Sheet_MiniBoss_Rat.png", sf::Vector2f(0, 0), 4, 1, 181, 126, IDLE_ENEMY, 0.15f, true, true);
//AnimationManager animBunnySlime = AnimationManager("Assets/Enemy/Bunny_Slime_Anim.png", sf::Vector2f(0, 0), 7, 2, 90, 64, IDLE_ENEMY, 0.15f, true, true);
AnimationManager animSkeleton = AnimationManager("Assets/Enemy/Sprite_Sheet_Squelette.png", sf::Vector2f(0, 0), 4, 2, 88, 111, IDLE_ENEMY, 0.15f, true, true);
AnimationManager animBossGoblin = AnimationManager("Assets/Enemy/Sprite_Sheet_Boss1.png", sf::Vector2f(0, 0), 4, 2, 134, 162, IDLE_ENEMY, 0.15f, true, true);
AnimationManager animBossSlime = AnimationManager("Assets/Enemy/Boss_Slime-Anim.png", sf::Vector2f(0, 0), 5, 3, 80, 80, IDLE_ENEMY, 0.15f, true, true);
AnimationManager animBossMage = AnimationManager("Assets/Enemy/Sprite_Sheet_Boss_Mage.png", sf::Vector2f(0, 0), 9, 2, 327, 135, IDLE_ENEMY, 0.2f, true, true);



AnimationManager animCursor = AnimationManager("Assets/Battle_Cursor-Anim.png", sf::Vector2f(0, 0), 6, 0, 18, 18, 0, 0.1f, true, true);
Cursor cursor(animCursor);

// Un flash par ennemi, meme index que enemies
static std::vector<HitFlash> enemyHitFlashes;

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
	, actionTableTexture("Assets/Tutorial_Sprite/Enemy_Table.png")
	, actionTableSprite(actionTableTexture)
	, enemyDescriptionTexture("Assets/Ui/hudEnemy.png")
	, enemyDescriptionSprite(enemyDescriptionTexture)
	, enemyLifeBarSprite(enemyDescriptionTexture)
	, enemyDescription(font)
	, fireBallBuffer("Assets/Sound and Music/Fireball 3.ogg")
	, fireBallSound(fireBallBuffer)
	, swordAttackBuffer("Assets/Sound and Music/Sword Attack 1.ogg")
	, swordAttackSound(swordAttackBuffer)


{
	if (!font.openFromFile(FONT))
	{
		std::cout << "Impossible de charger " << FONT << std::endl;
		return;
	}
	enemyDescription.setCharacterSize(50);
	enemyDescription.setScale(sf::Vector2f(0.25, 0.25));
	enemyDescription.setOutlineColor(sf::Color::Black);
	enemyDescription.setOutlineThickness(5.f);
	enemyDescription.setPosition({ sf::Vector2f((SCREEN_WIDTH * 1.5f) ,(SCREEN_HEIGHT * 1.5f) + 45) });

	actionTableSprite.setTextureRect({ { 0,0 },{ 182,62 } });
	actionTableSprite.setScale({ 0.8,0.8 });
	actionTableSprite.setPosition(sf::Vector2f((SCREEN_WIDTH * 1.5f) + 85, (SCREEN_HEIGHT * 1.5f) + 65));

	enemyDescriptionSprite.setTextureRect({ { 0,0 },{ 84,50 } });
	enemyDescriptionSprite.setPosition(sf::Vector2f((SCREEN_WIDTH * 1.5f) - 18, (SCREEN_HEIGHT * 1.5f) + 52));

	enemyLifeBarSprite.setTextureRect({ { 84,0 },{ 68,5 } });
	enemyLifeBarSprite.setPosition(sf::Vector2f((enemyDescriptionSprite.getPosition().x) + 14, (enemyDescriptionSprite.getPosition().y)));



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

void CombatScene::StartCombat(const std::vector<EnemyClass>& _enemies)
{
	enemies.clear();
	enemyDiceValues.clear();

	for (const EnemyClass& enemy : _enemies)
	{
		SendEnemyToCombat(enemy);
	}

	enemyHitFlashes.assign(enemies.size(), HitFlash());
	playerHitFlash.Reset();

	cursor.SetWhoIsLock(0);
	timer = 0.f;
	timerCursor = 0.f;
	playerDiceRolled = false;
	victoryReached = false;
	currentSequence = PLAYER_ROLL;
}

void CombatScene::EndCombat(Player& _player, InventoryManager& _inventoryManager, LootableEquipmentManager& _lootableManager)
{
	if (victoryReached)
	{
		int gambleEquipement = rand() % 2;

		if (gambleEquipement == 1)
		{
			_inventoryManager.SetRandomEquipementFromLootable(_lootableManager, _player);
		}
	}

	_player.SetCounterDamage(false, 0);
	_player.SetCurrentState(IDLE_PLAYER);
	_player.GetAnimation().SetTotalFrame(4);
	_player.GetAnimation().SetCurrentFrame(0);
	enemyDiceValues.clear();
	victoryReached = false;
	playerHitFlash.Reset();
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

void CombatScene::StartBattle(Player& _player, const std::vector<EnemyClass>& _enemies)
{
	_player.SetTempScale(_player.GetAnimation().GetSprite().getScale());
	StartCombat(_enemies);
}

void CombatScene::LaunchBattle(Player& _player)
{
	if (_player.GetCaseIndex() == 30)
	{
		StartBattle(_player, { EnemyClass(animBossGoblin, MINI_BOSS_GOBLIN) });

		//switch (_player.GetSemiTurnCount())
		//{
		//case 1:
		//	StartBattle(_player, { EnemyClass(animBossGoblin, MINI_BOSS_GOBLIN) });
		//	break;
		//case 2:
		//	StartBattle(_player, { EnemyClass(animBossSlime, MINI_BOSS_CURSED_SLIME) });
		//	break;
		//default:
		//	break;
		//}
	}
	else if (_player.GetCaseIndex() == 0)
	{
		cout << "entrer dans la fonction" << endl;
		if (_player.GetSemiTurnCount() == 4)
		{
			cout << "Combat boss 1 market " << endl;

			StartBattle(_player, { EnemyClass(animBossKing, BOSS_RAT_KING) });
		}
		else if (_player.GetSemiTurnCount() == 8)
		{
			cout << "Combat boss 1 market " << endl;

			StartBattle(_player, { EnemyClass(animBossMage, BOSS_MAGE) });

		}

	}
	else
	{
		switch (_player.Getlevel())
		{
		case 0:
		case 1:
			StartBattle(_player, { EnemyClass(animGoblinShaman, GOBLIN_SHAMAN) });
			break;
		case 2:
			StartBattle(_player, { EnemyClass(animGoblinShaman, GOBLIN_SHAMAN), EnemyClass(animGoblinShaman, GOBLIN_SHAMAN) });
			break;
		case 3:
			StartBattle(_player, { EnemyClass(animSkeleton, SKELETON), EnemyClass(animGoblinShaman, GOBLIN_SHAMAN), EnemyClass(animGoblinShaman, GOBLIN_SHAMAN) });
			break;
		case 4:
			StartBattle(_player, { EnemyClass(animSkeleton, SKELETON), EnemyClass(animSkeleton, SKELETON), EnemyClass(animGoblinShaman, GOBLIN_SHAMAN) });
			break;
		case 5:
			StartBattle(_player, { EnemyClass(animWarrior, GOBLIN_WARRIOR) });
			break;
		case 6:
			StartBattle(_player, { EnemyClass(animWarrior, GOBLIN_WARRIOR), EnemyClass(animSkeleton, SKELETON) });
			break;
		case 7:
			StartBattle(_player, { EnemyClass(animRat, ENRAGED_RAT), EnemyClass(animSkeleton, SKELETON) });
			break;
		case 8:
			StartBattle(_player, { EnemyClass(animRat, ENRAGED_RAT), EnemyClass(animRat, ENRAGED_RAT), EnemyClass(animWarrior, GOBLIN_WARRIOR) });
			break;
		case 9:
			StartBattle(_player, { EnemyClass(animRat, ENRAGED_RAT), EnemyClass(animRat, ENRAGED_RAT), EnemyClass(animRat, ENRAGED_RAT) });
			break;
		default:
			break;
		}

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

void CombatScene::Update(sf::RenderWindow& _window, float _dt, Player& _player, Dice& _dice, Dice& _dice2, InventoryManager& _inventoryManager)
{
	float skyWidth = (float)backgroundTexture.getSize().x;
	skyOffset = fmodf(skyOffset + skySpeed * _dt, skyWidth);
	backgroundSprite.setPosition({ skyOrigin.x - skyOffset, skyOrigin.y });
	backgroundSprite2.setPosition({ skyOrigin.x - skyOffset + skyWidth, skyOrigin.y });

	cursor.Update(_dt);

	playerHitFlash.Update(_dt);
	enemyHitFlashes.resize(enemies.size());

	for (HitFlash& flash : enemyHitFlashes)
	{
		flash.Update(_dt);
	}

	//Player and enemies stop Attack annimation

	if (_player.GetAnimation().GetCurrentFrame() == _player.GetAnimation().GetTotalFrame() - 1 && _player.GetAnimation().GetCurrentState() == ATTACK_PLAYER)
	{
		_player.SetCurrentState(IDLE_PLAYER);
		_player.GetAnimation().SetTotalFrame(4);
		_player.GetAnimation().SetCurrentFrame(0);
	}


	cursor.SetActiveOrNot(true);

	for (unsigned i = 0; i < enemies.size(); )
	{
		enemies[i].GetAnimation().GetSprite().setOrigin(sf::Vector2f((float)enemies[i].GetAnimation().GetFrameWidth() / 2.f, (float)enemies[i].GetAnimation().GetFrameHeight()));
		enemies[i].GetAnimation().GetSprite().setScale(sf::Vector2f(-1.f, 1.f));
		int prevFrame = enemies[i].GetAnimation().GetCurrentFrame();
		enemies[i].Update(_dt, currentSequence);

		if (enemies[i].GetAnimation().GetCurrentState() == ATTACK_ENEMY
			&& prevFrame == enemies[i].GetAnimation().GetTotalFrame() - 1
			&& enemies[i].GetAnimation().GetCurrentFrame() == 0)
		{
			enemies[i].SetCurrentState(IDLE_ENEMY);
			enemies[i].GetAnimation().SetAnimationSpeed(0.15f);
			enemies[i].GetAnimation().SetTotalFrame(4);

		}
		if (enemies[i].GetAnimation().GetCurrentFrame() == enemies[i].GetAnimation().GetTotalFrame() - 1 && enemies[i].GetAnimation().GetCurrentState() == CURSE_ENEMY)
		{
			enemies[i].SetCurrentState(IDLE_ENEMY);
			enemies[i].GetAnimation().SetTotalFrame(5);
			enemies[i].GetAnimation().SetCurrentFrame(0);
		}

		if (enemies[i].GetEnemyDead() && !enemyHitFlashes[i].IsActive())
		{
			_player.AddCoins(enemies[i].DropCoins());
			enemies.erase(enemies.begin() + i);
			enemyHitFlashes.erase(enemyHitFlashes.begin() + i);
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
	if (!enemies.empty() && (unsigned)cursor.GetWhoIsLock() >= enemies.size())
	{
		cursor.SetWhoIsLock(enemies.size() - 1);
	}

	// Verifie apres la suppression des morts : un counter peut tuer le dernier ennemi pendant PLAYER_ROLL
	if (enemies.empty() && currentSequence != VICTORY && currentSequence != DEFEAT)
	{
		currentSequence = VICTORY;
		timer = 0.f;
	}

	if (_player.isAlive == true && _player.GetHP() <= 0)
	{
		_player.isAlive = false;
		timer = 0.f;
		currentSequence = DEFEAT;
	}

	_player.GetAnimation().GetSprite().setScale(sf::Vector2f(1.f, 1.f));
	_player.GetAnimation().GetSprite().setPosition(playerSpawn);


	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);


	// Alice part ofr enemy description
	if (enemies.size() != 0)
	{
		int enemyHP = enemies[cursor.EnemyLock].GetHp();
		int enemyMaxHP = enemies[cursor.EnemyLock].GetMaxHp();
		enemyDescription.setString("                      " + std::to_string(enemyHP) + " / " + std::to_string(enemyMaxHP) + "\n" + std::to_string(enemies[cursor.EnemyLock].GetDamage()) + " Damages" + "\n"
			+ std::to_string(enemies[cursor.EnemyLock].GetBlockPoint()) + " Block points");
		float pourcentHPBar = (float)((float)enemyHP / (float)enemyMaxHP);
		if (pourcentHPBar > 1)
		{
			pourcentHPBar = 1;
		}
		enemyLifeBarSprite.setTextureRect({ { 84,0 },{ (int)(68.f * pourcentHPBar),5 } });
	}

	// To ir for alice part

	switch (currentSequence)
	{
	case PLAYER_ROLL:
		timerCursor += _dt;

		if (_dice2.GetDiceActivate())
		{
			_dice.GetAnimation().GetSprite().setPosition({ playerSpawn.x + 20.f, playerSpawn.y - 70.f });
			_dice.DisplayDiceValue(_dt, (KEY(KEY_CHOICE::Space)));


			_dice2.GetAnimation().GetSprite().setPosition({ playerSpawn.x - 20.f, playerSpawn.y - 70.f });
			_dice2.DisplayDiceValue(_dt, (KEY(KEY_CHOICE::Space)));
		}
		else
		{
			_dice.GetAnimation().GetSprite().setPosition({playerSpawn.x, playerSpawn.y - 70.f});
			_dice.DisplayDiceValue(_dt, (KEY(KEY_CHOICE::Space)));
		}


		if (!enemies.empty() && timerCursor > 0.2)
		{
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
			{
				if (cursor.EnemyLock == 0)
				{
					cursor.EnemyLock = enemies.size() - 1;
				}
				else
				{
					cursor.SetWhoIsLock((cursor.GetWhoIsLock() - 1) % enemies.size());
				}
				timerCursor = 0.f;
			}
			if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
			{
				cursor.SetWhoIsLock((cursor.GetWhoIsLock() + 1) % enemies.size());
				timerCursor = 0.f;
			}

		}
		switch (enemies[cursor.EnemyLock].type)
		{
		case GOBLIN_SHAMAN:
			actionTableSprite.setTextureRect({ { 0,62 },{ 182,62 } });
			break;
		case SKELETON:
			actionTableSprite.setTextureRect({ { 0,124 },{ 182,62 } });
			break;
		case GOBLIN_WARRIOR:
			actionTableSprite.setTextureRect({ { 0,186 },{ 182,62 } });
			break;
		case ENRAGED_RAT:
			actionTableSprite.setTextureRect({ { 0,0 },{ 182,62 } });
			break;
		case MINI_BOSS_GOBLIN:
			actionTableSprite.setTextureRect({ { 0,62 },{ 182,62 } });
			break;
		case MINI_BOSS_CURSED_SLIME:
			break;
		case BOSS_RAT_KING:
			actionTableSprite.setTextureRect({ { 0,248 },{ 182,62 } });
			break;
		case BOSS_MAGE:
			break;
		default:
			break;
		}

		if (_dice.GetPlayAnimationState()) 
		{
			if (_dice2.GetDiceActivate())
			{
				if (_dice2.GetPlayAnimationState())
				{
					playerDiceRolled = true;
					timer = 0.f;
				}

			}
			else
			{
				playerDiceRolled = true;
				timer = 0.f;
			}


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
		cursor.SetActiveOrNot(false);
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
			enemies[i].SetIsCursing(false);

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
			else if (action == CURSE)
			{
				enemies[i].SetIsCursing(action == CURSE);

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
		_player.SetBlockPoint(0);
		int tempDamage = 0;
		int tempSubDamage = 0;
		int blockPointTemp = 0;
		int counterDamageTemp = 0;
		if (_dice.GetDeactivatedValue() != _dice.GetValue())
		{
			equipmentsInCombat = _inventoryManager.EquipmentAtCol(_dice.GetValue());

			if (_dice2.GetDiceActivate())
			{
				equipmentsInCombat2 = _inventoryManager.EquipmentAtCol(_dice2.GetValue());
			}
		}

		for (unsigned i = 0; i < equipmentsInCombat.size(); i++)
		{
			EquipmentName nameTemp = equipmentsInCombat[i]->GetName();

			if (nameTemp == SWORD || nameTemp == SCIMITAR || nameTemp == DAGGER || nameTemp == SPEAR || nameTemp == AXE)
			{
				swordAttackSound.play();
			}
			else if (nameTemp == MULTISPELL || nameTemp == MONOSPELL)
			{
				fireBallSound.play();
			}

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
				tempSubDamage += equipmentsInCombat[i]->GetSecondDamage();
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

		if (_dice2.GetDiceActivate())
		{
			for (unsigned i = 0; i < equipmentsInCombat2.size(); i++)
			{
				EquipmentName nameTemp = equipmentsInCombat2[i]->GetName();

				if (nameTemp == SWORD || nameTemp == SCIMITAR || nameTemp == DAGGER || nameTemp == SPEAR || nameTemp == AXE)
				{
					swordAttackSound.play();
				}
				else if (nameTemp == MULTISPELL || nameTemp == MONOSPELL)
				{
					fireBallSound.play();
				}


				switch (nameTemp)
				{
				case SWORD:
				case SCIMITAR:
				case DAGGER:
				case SPEAR:
				case AXE:
				case MULTISPELL:
				case MONOSPELL:
					if (timer > 1.5f)
					{
						if (nameTemp == MULTISPELL || nameTemp == MONOSPELL)
						{
							fireBallSound.play();
						}
						else
						{
							swordAttackSound.play();
						}
					}
					tempDamage += equipmentsInCombat2[i]->GetMainDamage();
					tempSubDamage += equipmentsInCombat2[i]->GetSecondDamage();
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
		}

		// Applique le counter total des deux des
		_player.SetCounterDamage(counterDamageTemp > 0, counterDamageTemp);


		if (timer > 1.5f)
		{
			if (tempDamage > 0)
			{
				_player.SetCurrentState(ATTACK_PLAYER);
				_player.GetAnimation().SetTotalFrame(8);

			}
			if (!enemies.empty())
			{
				enemies[cursor.GetWhoIsLock()].TakeOffHp(tempDamage);
				if (tempDamage > 0)
				{
					enemyHitFlashes[cursor.GetWhoIsLock()].Trigger();
				}
				if (tempSubDamage > 0 && enemies.size() > 1)
				{
					if (cursor.GetWhoIsLock() + (unsigned)1 < enemies.size())
					{
						enemies[cursor.GetWhoIsLock() + 1].TakeOffHp(tempSubDamage);
						enemyHitFlashes[cursor.GetWhoIsLock() + 1].Trigger();

					}
					if (cursor.GetWhoIsLock() + (unsigned)2 < enemies.size())
					{
						enemies[cursor.GetWhoIsLock() + 2].TakeOffHp(tempSubDamage);
						enemyHitFlashes[cursor.GetWhoIsLock() + 2].Trigger();
					}




				}
			}

			timer = 0.f;
			currentSequence = ENEMY_ACTION;


		}
		break;
	}

	case ENEMY_ACTION:
	{
		bool enemyStillFlashing = false;
		for (const HitFlash& flash : enemyHitFlashes)
		{
			enemyStillFlashing = enemyStillFlashing || flash.IsActive();
		}
		if (enemyStillFlashing)
		{
			break;
		}

		const auto hpBeforeAttacks = _player.GetHP();
		const int counterDamage = _player.GetCounterDamage();

		for (unsigned i = 0; i < enemies.size() && i < enemyDiceValues.size(); i++)
		{
			int action = enemies[i].actionList[enemyDiceValues[i] - 1];
			int hitCount = 0;

			if (action == ATTACK || action == BLOCK_ATTACK)
			{
				hitCount = 1;
				enemies[i].SetCurrentState(ATTACK_ENEMY);
				enemies[i].GetAnimation().SetTotalFrame(5);

				if (enemies[i].type == ENRAGED_RAT)
				{
					enemies[i].GetAnimation().SetTotalFrame(4);
				}
				if (enemies[i].type == MINI_BOSS_CURSED_SLIME)
				{
					enemies[i].GetAnimation().SetTotalFrame(6);
				}
			}
			else if (action == ATTACK_DOUBLE)
			{
				hitCount = 2;
				enemies[i].SetCurrentState(ATTACK_ENEMY);

				if (enemies[i].type == ENRAGED_RAT)
				{
					enemies[i].GetAnimation().SetTotalFrame(4);
				}
			}
			else if (action == CURSE)
			{
				enemies[i].SetCurrentState(CURSE_ENEMY);
				enemies[i].GetAnimation().SetTotalFrame(12);
			}

			// Chaque coup recu inflige le counter a l'attaquant
			for (int hit = 0; hit < hitCount; hit++)
			{
				_player.TakeDamage(enemies[i].GetDamage());

				if (counterDamage > 0)
				{
					enemies[i].TakeOffHp(counterDamage);
					enemyHitFlashes[i].Trigger();
				}
			}
		}

		if (_player.GetHP() < hpBeforeAttacks)
		{
			playerHitFlash.Trigger();
		}

		if (_player.isAlive)
		{
			currentSequence = PLAYER_ROLL;
		}

		break;
	}
	case VICTORY:

		if (enemies[0].type == BOSS_MAGE || enemies[0].type == BOSS_RAT_KING && _player.GetSemiTurnCount() >= 4)
		{
			_player.SetBossWin(true);
		}

		cursor.SetActiveOrNot(false);
		timer += _dt;

		if (timer > victoryDuration)
		{
			victoryReached = true;
			_player.GetAnimation().GetSprite().setScale({ 1.f, 1.f });

		}
		break;
	case DEFEAT:
		cursor.SetActiveOrNot(false);

		timer += _dt;
		if (timer > defeatDuration)
		{
			defeatReached = true;
			SetGameState(GAME_OVER);
		}
		break;
	default:
		break;
	}

}

void CombatScene::Draw(sf::RenderWindow& _window, Player& _player, Dice& _dice, Dice& _dice2)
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
		if (i < enemyHitFlashes.size())
		{
			enemyHitFlashes[i].Draw(_window, enemies[i].GetAnimation().GetSprite());
		}
		else
		{
			_window.draw(enemies[i].GetAnimation().GetSprite());
		}
		if (cursor.GetWhoIsLock() > enemies.size() && !enemies.empty())
		{
			cursor.SetWhoIsLock(enemies.size() - 1);
		}

		if (!enemies.empty())
		{
			sf::Vector2f target = enemySpawns[cursor.GetWhoIsLock()];
			cursor.GetAnimation().GetSprite().setPosition({ target.x, target.y - enemies[cursor.GetWhoIsLock()].GetAnimation().GetFrameHeight() - 10 });
			if (enemies[cursor.GetWhoIsLock()].type == ENRAGED_RAT)
			{
				target.x += enemies[cursor.GetWhoIsLock()].GetAnimation().GetFrameWidth() / 7;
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
			DrawEnemyDice(_window, _dice, i, enemyDiceValues[i], { enemySpawns[i].x, enemySpawns[i].y - enemies[i].GetAnimation().GetFrameHeight() });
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
	cursor.GetAnimation().GetSprite().setOrigin({
		cursor.GetAnimation().GetFrameWidth() / 2.f,
		cursor.GetAnimation().GetFrameHeight() / 2.f });

	if (cursor.Show)
	{
		cursor.Draw(_window);
	}
	if (enemies.size() != 0)
	{
		_window.draw(enemyDescription);
		_window.draw(enemyDescriptionSprite);
		_window.draw(enemyLifeBarSprite);
		_window.draw(actionTableSprite);
	}
}