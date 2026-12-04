#pragma once
#include "Common.h"
#include "Equipment.hpp"

typedef struct Potion
{
	float HealthRatio = 0.3f;
	bool isEmpty = false;
}Potion;

typedef enum PlayerState
{
	IDLE,
	WALK,
	ATTACK

}PlayerState;



class Player
{
public:

	Player(int _HP, int _Damage, AnimationManager _animation, string _pathBattleScene);
	~Player();

	int GetHP();
	int GetDamage();
	int GetCoins();
	int GetCaseIndex();
	int GetDiceAmount();
	int GetTurnLeftCursed();
	

	void SetHP(int _value);
	void SetDamage(int _equipment1, int _equipment2);
	void SetCaseIndex(int _caseIndex);
	void SetCoin(int _value) { coins = _value; };
	void SetDiceAmount(int _value) { diceAmount = _value; };
	void SetTurnLeftCursed(int _value) { turnLeftCursed = _value; };

	Equipment GetEquipmentFromInventory(int _index);
	float GetVisualDamage();
	void TakeDamage(int _Damage);
	void UsePotion();

	void SendToInventory(Equipment* _equipment);

	std::vector<Potion> potionInventory;
	std::vector<Equipment> equipmentInventory;



	void Draw(sf::RenderWindow& _window);

	AnimationManager& GetAnimation() { return playerSpriteAnimation; };

	void MovePlayer(float _dt, int _numberMove, sf::View& _view, sf::Vector2f _case1, sf::Vector2f _case2);


	void Update(float _dt, sf::Vector2f _pos);


	void ActivateFight(bool _fight) { isFighting = _fight; };

	int maxHP = 100;
	bool isAlive = true;

	void MoveTimerIncremente(float _dt) { moveTimer += _dt; };
	float GetMoveTimer() { return moveTimer; };
	void SetMoveTimer(float _moveTimerValue) { moveTimer = _moveTimerValue; };

	void SetIsMoving(bool _isMoving) { isMoving = _isMoving; };
	bool GetIsMoving() { return isMoving; };

	void SetCurrentState(PlayerState _state) { state = _state; playerSpriteAnimation.SetCurrentState((int)state); };

private:

	int hp = 100;
	int coins = 200;

	float visualDamage = 0;
	int damage = 25;

	int caseIndex = 0;

	int diceAmount = 1;
  
	PlayerState state = IDLE;

	AnimationManager playerSpriteAnimation;

	bool isFighting = false; 

	float moveTimer = 0.0f;
	float isMoving = false;

	int turnLeftCursed;
	float numberMove = 0;

};



