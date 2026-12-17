#pragma once
#ifndef ENEMY_H
#define ENEMY_H

#include "Common.h"

typedef enum EnemyType
{
	GOBLIN_SHAMAN,
	SKELETON,
	GOBLIN_WARRIOR,
	ENRAGED_RAT,
	MINI_BOSS_GOBLIN,
	MINI_BOSS_CURSED_SLIME,
	BOSS_RAT_KING,
	BOSS_MAGE,

}EnemyType;

typedef enum EnemyState
{
	IDLE_ENEMY,
	ATTACK_ENEMY,
	CURSE_ENEMY
}EnemyState;


typedef enum EnemyAction
{
	ATTACK,
	ATTACK_DOUBLE,
	BLOCK,
	BLOCK_ATTACK,
	CURSE,
	NONE

}EnemyAction;;


class EnemyClass
{
public:



	//Constructeur de création de l'ennemi
	EnemyClass(AnimationManager _animation, EnemyType _type);
	~EnemyClass();

	int GetHp() { return hp; };
	int GetMaxHp() { return maxHp; };

	AnimationManager& GetAnimation() { return spriteAnimation; };

	//Gestion des hp de l'ennemi
	void SetHp(int _hp) { hp = _hp; };
	void TakeOffHp(int _Value) {
		if (isBlocking)
		{
			int blockedDamage = _Value - blockPoint;

			if (blockedDamage < 0)
			{
				_Value = 0;
			}

			hp = hp - _Value;

			if (hp < 0)
			{
				hp = 0;
			}
		}
		else
		{
			hp = hp - _Value;
			if (hp < 0)
			{
				hp = 0;
			}
		}
	};
	void AddHp(int _hp) { hp += _hp; };
	void SetDamage(int _damage) { damage = _damage; };
	void SetCurrentState(EnemyState _state);

	int GetBlockPoint() { return blockPoint; };
	int GetDamage() { return damage; };


	void ActivateFight(bool _activate) { enemyInFight = _activate; };
	void ActiveDeadEnemy(bool _dead) { enemyDead = _dead; };
	void Update(float _dt, int combatPhase);
	void Draw(sf::RenderWindow& _window);

	std::vector<EnemyAction> actionList;

	void SetIsBlocking(bool _isBlocking) { isBlocking = _isBlocking; };
	void SetIsAttacking(bool _isAttacking) { isAttacking = _isAttacking; };
	void SetIsBlockingAndAttacking(bool _isBlockingAndAttacking) { isBlockingAndAttacking = _isBlockingAndAttacking; };
	void SetIsDoubleAttacking(bool _isDoubleAttacking) { isDoubleAttacking = _isDoubleAttacking; };
	void SetIsCursing(bool _isCursing) { isCursing = _isCursing; };

	bool GetIsBlocking() { return isBlocking; };
	bool GetIsAttacking() { return isAttacking; };
	bool GetIsBlockingAndAttacking() { return isBlockingAndAttacking; };
	bool GetIsDoubleAttacking() { return isDoubleAttacking; };
	bool GetIsCursing() { return isCursing; };
	bool GetEnemyDead() { return enemyDead; };


	int DropCoins() { return (int)(maxHp * 0.80f); };

	EnemyType type;
	EnemyState state = IDLE_ENEMY;

protected:


	AnimationManager spriteAnimation;
	int hp;
	int maxHp;
	int blockPoint;
	int damage;

	int dropCoins;
	int rollValue;


	bool enemyDead = false;
	bool isBlocking = false;
	bool isAttacking = false;
	bool isBlockingAndAttacking = false;
	bool isDoubleAttacking = false;
	bool isCursing = false;

	bool enemyInFight = false;


};


#endif