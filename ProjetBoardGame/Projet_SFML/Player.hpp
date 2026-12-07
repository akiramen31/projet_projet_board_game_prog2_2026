#pragma once
#include "Common.h"
#include "Equipment.hpp"
//Made by Kilian
typedef struct Potion
{
	float HealthRatio = 0.3f;
	bool isEmpty = false;
}Potion;
///////////////////

//Made by Loris
typedef enum PlayerState
{
	IDLE,
	WALK,
	ATTACK

}PlayerState;
///////////////////



class Player
{
public:
	//Made by Kilian
	Player(int _HP, int _Damage, AnimationManager _animation, string _pathBattleScene);
	~Player();
	void SetHP(int _value);
	void SetDamage(int _equipment1, int _equipment2);
	void SetCaseIndex(int _caseIndex);
	void SetCoin(int _value) { coins = _value; };

	int GetHP();
	int GetDamage();
	int GetCoins();
	int GetCaseIndex();

	Equipment GetEquipmentFromInventory(int _index);
	void SendToInventory(Equipment* _equipment);

	float GetVisualDamage();
	void TakeDamage(int _Damage);
	void UsePotion();
	std::vector<Potion> potionInventory;
	std::vector<Equipment> equipmentInventory;
	
	void Draw(sf::RenderWindow& _window);
	void Update(float _dt, sf::Vector2f _pos);
	AnimationManager& GetAnimation() { return playerSpriteAnimation; };

	int maxHP = 100;
	bool isAlive = true;
	//////////////////



	////Made by Akira
	int GetDiceAmount();
	int GetTurnLeftCursed();
	void SetDiceAmount(int _value) { diceAmount = _value; };
	void SetTurnLeftCursed(int _value) { turnLeftCursed = _value; };
	////////////////











	//Made by Loris
	void MovePlayer(float _dt, int _numberMove, sf::View& _view, sf::Vector2f _case1, sf::Vector2f _case2);
	void ActivateFight(bool _fight) { isFighting = _fight; };
	void MoveTimerIncremente(float _dt) { moveTimer += _dt; };
	float GetMoveTimer() { return moveTimer; };
	void SetMoveTimer(float _moveTimerValue) { moveTimer = _moveTimerValue; };

	void SetIsMoving(bool _isMoving) { isMoving = _isMoving; };
	bool GetIsMoving() { return isMoving; };

	void SetCurrentState(PlayerState _state) { state = _state; playerSpriteAnimation.SetCurrentState((int)state); };
	//////////////////////

private:
	//Made by Kilian
	int hp = 100;
	int coins = 200;

	float visualDamage = 0;
	int damage = 25;

	int caseIndex = 0;

	AnimationManager playerSpriteAnimation;
	///////////////////



	//Made by Akira
	int diceAmount = 1;
	int turnLeftCursed;
	float numberMove = 0;
	///////////////////


	//Made by Loris


	PlayerState state = IDLE;


	bool isFighting = false;

	float moveTimer = 0.0f;
	float isMoving = false;

	///////////////////


};



