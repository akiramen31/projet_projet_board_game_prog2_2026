#include "Enemy.hpp"


EnemyClass::EnemyClass(AnimationManager _animation, EnemyType _type) : spriteAnimation(_animation)
{
	hp = 0;
	damage = 0;
	blockPoint = 0;
	dropCoins = 0;
	maxHp = hp;

	switch (_type)
	{
	case GOBLIN:
		hp = 70;
		damage = 25;
		blockPoint = 10;
		maxHp = hp;
		dropCoins = 100;
		break;
	case GOBLIN_SHAMAN:
		hp = 150;
		damage = 60;
		blockPoint = 20;
		maxHp = hp;
		dropCoins = 220;
		break;
	case ENRAGED_RAT:
		hp = 175;
		damage = 50;
		blockPoint = 40;
		maxHp = hp;
		dropCoins = 270;
		break;
	case SLIME_BEAR:
		hp = 300;
		damage = 80;
		blockPoint = 40;
		maxHp = hp;
		dropCoins = 400;
		break;
	case MINI_BOSS_GOBLIN:
		hp = 200;
		damage = 60;
		blockPoint = 25;
		maxHp = hp;
		dropCoins = 270;
		break;
	case MINI_BOSS_CURSED_SLIME:
		hp = 400;
		damage = 220;
		blockPoint = 50;
		maxHp = hp;
		dropCoins = 600;
		break;
	case BOSS_RAT_KING:
		hp = 500;
		damage = 50;
		blockPoint = 40;
		maxHp = hp;
		dropCoins = 550;
		break;
	default:
		break;
	}
}

EnemyClass::~EnemyClass()
{


}

void EnemyClass::Update(float _dt)
{
	spriteAnimation.UpdateAnimation(_dt);


}

void EnemyClass::Draw(sf::RenderWindow& _window)
{
	if (enemyInFight)
	{


		_window.draw(spriteAnimation.GetSprite());
	}

}

