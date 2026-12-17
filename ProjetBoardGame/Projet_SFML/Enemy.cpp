#include "Enemy.hpp"

//Made by kilian, temporary solution, will make it so the update functions works with the sequence of the fight


EnemyClass::EnemyClass(AnimationManager _animation, EnemyType _type) : spriteAnimation(_animation)
{
	hp = 0;
	damage = 0;
	blockPoint = 0;
	dropCoins = 0;
	maxHp = hp;
	rollValue = 0;
	type = GOBLIN_SHAMAN;

	switch (_type)
	{
	case GOBLIN_SHAMAN:
		hp = 70;
		damage = 25;
		blockPoint = 10;
		maxHp = hp;
		dropCoins = 100;

		actionList.push_back(NONE);
		actionList.push_back(ATTACK);
		actionList.push_back(ATTACK);
		actionList.push_back(ATTACK);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK);
		type = GOBLIN_SHAMAN;

		break;
	case SKELETON:
		hp = 150;
		damage = 60;
		blockPoint = 20;
		maxHp = hp;
		dropCoins = 220;

		actionList.push_back(ATTACK);
		actionList.push_back(ATTACK);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK);
		type = SKELETON;
		break;
	case GOBLIN_WARRIOR:
		hp = 175;
		damage = 50;
		blockPoint = 40;
		maxHp = hp;
		dropCoins = 270;
		actionList.push_back(NONE);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK);
		actionList.push_back(ATTACK);
		actionList.push_back(ATTACK_DOUBLE);
		type = GOBLIN_WARRIOR;
		break;
	case ENRAGED_RAT:
		hp = 300;
		damage = 80;
		blockPoint = 40;
		maxHp = hp;
		dropCoins = 400;
		actionList.push_back(NONE);
		actionList.push_back(ATTACK);
		actionList.push_back(ATTACK);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK);
		type = ENRAGED_RAT;

		break;
	case MINI_BOSS_GOBLIN:
		hp = 200;
		damage = 60;
		blockPoint = 25;
		maxHp = hp;
		dropCoins = 270;
		actionList.push_back(NONE);
		actionList.push_back(ATTACK);
		actionList.push_back(ATTACK);
		actionList.push_back(ATTACK);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK);
		type = MINI_BOSS_GOBLIN;

		break;
	case MINI_BOSS_CURSED_SLIME:
		hp = 400;
		damage = 220;
		blockPoint = 50;
		maxHp = hp;
		dropCoins = 600;
		actionList.push_back(CURSE);
		actionList.push_back(ATTACK);
		actionList.push_back(ATTACK);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK);
		type = MINI_BOSS_CURSED_SLIME;

		break;
	case BOSS_RAT_KING:
		hp = 500;
		damage = 50;
		blockPoint = 40;
		maxHp = hp;
		dropCoins = 550;
		actionList.push_back(NONE);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK_ATTACK);
		actionList.push_back(ATTACK_DOUBLE);
		actionList.push_back(ATTACK);
		type = BOSS_RAT_KING;
		break;
	case BOSS_MAGE:
		hp = 500;
		damage = 50;
		blockPoint = 40;
		maxHp = hp;
		dropCoins = 550;
		actionList.push_back(NONE);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK);
		actionList.push_back(BLOCK_ATTACK);
		actionList.push_back(ATTACK_DOUBLE);
		actionList.push_back(ATTACK);
		type = BOSS_MAGE;
		break;
	default:
		break;
	}
}

EnemyClass::~EnemyClass()
{


}

void EnemyClass::SetCurrentState(EnemyState _state)
{

	if (state != _state)
	{
		spriteAnimation.Restart();

	}

	state = _state;
	spriteAnimation.SetCurrentState((int)state);
}

void EnemyClass::Update(float _dt, int combatPhase)
{
	spriteAnimation.UpdateAnimation(_dt);

	if (hp <= 0)
	{
		ActiveDeadEnemy(true);
	}

}

void EnemyClass::Draw(sf::RenderWindow& _window)
{
	if (enemyInFight)
	{
		_window.draw(spriteAnimation.GetSprite());
	}

}

