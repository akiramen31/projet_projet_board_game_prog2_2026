// Biggest part made by : Kilian
//
// Modification by : Loris
//	- modification : Move and animation
//
// Modification by : Akira
//	- modification : Malediction and dice
// 
//

#pragma once
#ifndef PLAYER_HPP
#define PLAYER_HPP
#include "Common.h"
#include "Equipment.hpp"
#include "Dice.hpp"
#include "Game.h"
#include "Cursor.hpp"


//Made by Kilian
#define PLAYER_SPEED 20
#define MARGE 5.f
#define MAX_POTION 3
#define BASE_POTION 2

typedef struct Potion
{
	float HealthRatio = 0.3f;
	bool isEmpty = false;
	bool isHovered = false;
	sf::Sprite potionSprite;
}Potion;

///////////////////

//Made by Loris
typedef enum PlayerState
{
	IDLE_PLAYER,
	WALK_PLAYER,
	ATTACK_PLAYER

}PlayerState;
///////////////////

class PotionManager
{
public:
	PotionManager();
	~PotionManager();
	void LoadPotion();
	void Update();
	void Draw(sf::RenderWindow& _window);
	static sf::Vector2f basePosition;
	sf::Sprite GetSprite();
	std::vector<Potion> potionInventory;
	int activePotion = BASE_POTION;

private:

	sf::Texture potionTexture;
	sf::Sprite potionSprite;
};

class Player
{
public:
	//Made by Kilian
	Player(int _HP, int _Damage, AnimationManager _animation, string _pathBattleScene);
	~Player();

	// Basic attributes setters for the player
	void SetHP(int _value);
	void SetDamage(int _damage) { damage = _damage; };
	void SetBlockPoint(int _blockpoint) { blockPoint = _blockpoint; };
	void SetCaseIndex(int _caseIndex);
	void SetCoin(int _value) { coins = _value; };

	void FullHealPlayer() { hp = maxHP; };

	// Basic attributes getter for the player
	int GetHP() { return hp;  };
	int GetDamage() { return damage; };
	int GetCoins() { return coins; };
	int GetBlockPoint() { return blockPoint; };
	int GetCaseIndex() { return caseIndex; };

	void AddCoins(int _coins) { coins += _coins; };
	void LooseCoins(int _coins) { coins -= _coins; };

	// Function to retrieve a specific equipment from the player's inventory based on the provided index.
	Equipment GetEquipmentFromInventory(int _index);

	// Function to add equipment to the player's inventory, allowing for future management and usage of equipment items.
	void SendGetCoinsToInventory(Equipment* _equipment);

	float GetVisualDamage();
	// function to make the player take damages
	void TakeDamage(int _Damage);

	// function to make the player consumme a full potion
	static void LoadPotionManagerLink(PotionManager* _potionmanager);
	void UsePotion(int _index);
	void AddPotion();
	void LoosePotion();

	void FillPotion(bool _allPotion);
	void EmptyPotion();

	// the 2 vectors below are the player's inventory for potions and equipment, allowing for management and usage of these items during gameplay.
	std::vector<Equipment> equipmentInventory;

	void Draw(sf::RenderWindow& _window);


	void MovePlayer(float _dt, int _numberMove, sf::View& _view, int _case1, std::map<int, Cell>& _m_board, bool _diceThrow);

	void Update(float _dt, Dice& _dice, sf::View& _playerView, map<int, Cell>& _m_board, int scene);

	//overload for the use potion
	void Update(sf::RenderWindow& _window);
	bool hasExitedMarket = false;

	AnimationManager& GetAnimation() { return playerSpriteAnimation; };

	int numberMove = 0;
	int maxHP = 100;
	bool isAlive = true;
	//////////////////
	sf::Vector2f tempScale;


	int Getlevel() { return level; }
	sf::Vector2f GetTempScale() { return tempScale; };
	void SetTempScale(sf::Vector2f _tempScale) { tempScale = _tempScale; };
	void SetCounterDamage(bool _isActive, int _value);
	int GetCounterDamage() { return counterDamage; };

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

	void Case10TravelConfirm(bool _confirm) { case10Travel = _confirm; };
	void Case20TravelConfirm(bool _confirm) { case20Travel = _confirm; };
	void Case30TravelConfirm(bool _confirm) { case30Travel = _confirm; };

	bool GetCase10Travel() { return case10Travel; };
	bool GetCase20Travel() { return case20Travel; };
	bool GetCase30Travel() { return case30Travel; };

	int GetSemiTurnCount() { return semiTurnCount; };
	void IncrementeSemiTurnCount() { semiTurnCount++; };

	static PotionManager* potionManager;

	// HERE ALICE //

	bool isKeyPPressed = false;
	bool isKeyOPressed = false;
	bool isKeyKPressed = false;
	bool isKeyLPressed = false;
	bool isMousePressed = false;

	// TO HERE //
	int GetStepCount() { return stepCount; };

	void SetIsInMarket(bool _state) { isInMarket = _state; };
	bool GetIsInMarket() { return isInMarket; };

	void SetIsInBlackSmith(bool _state) { isInBlackSmith = _state; };
	bool GetIsInBlackSmith() { return isInBlackSmith; };

	bool GetInCurrentCellState() { return inCurrentCell; };
	void SetInCurrentCellState(bool _state) { inCurrentCell = _state; };

	int GetLastCell() { return lastCell; };
	void SetLastCell(int _lastCell) { lastCell = _lastCell; };

	int GetNumberMovePlayer() { return numberMovePlayer; };
	void SetNumberMoveplayer(int _numberMovePlayer) { numberMovePlayer = _numberMovePlayer; };

	int GetNumberMoveInterCell() { return numberMoveInterCell; };
	void SetNumberMoveInterCell(int _numberMoveInterCell) { numberMoveInterCell = _numberMoveInterCell; };

	float GetTimerTransitionBoardToFight() { return timerTransitionBoardToFight; };
	void SetTimerTransitionBoardToFight(float _timer) { timerTransitionBoardToFight = _timer; };
	void IncrementationTimerTransitionBoardToFight(float _dt) { timerTransitionBoardToFight += _dt; };

	bool GetInCurrentBattleState() { return inCurrentBattle; };
	void SetInCurrentBattleState(bool _state) { inCurrentBattle = _state; };

	bool IsInMarket() { return isInMarket; };
	bool IsInBlackSmith() { return isInBlackSmith; };

	void SetBossWin(bool _state) { bossWin = _state; };
	bool GetBossWin() { return bossWin; };

private:
	//Made by Kilian
	int hp = 100;
	int coins = 200;

	float damage = 0;
	int blockPoint = 0;
	int counterDamage = 0;

	int caseIndex = 0;
	AnimationManager playerSpriteAnimation;
	///////////////////



	//Made by Akira
	int diceAmount = 1;
	int turnLeftCursed = 0;
	int lockedValue = -1;
	///////////////////


	//Made by Loris


	PlayerState state = IDLE_PLAYER;


	bool isFighting = false;

	float moveTimer = 0.0f;
	float isMoving = false;

	///////////////////


	bool case10Travel = false;
	bool case20Travel = false;
	bool case30Travel = false;

	//Check to know if the player travel the fountain location
	bool marketTravel = false;

	//can use these bool to put player in forge or market

	bool isInMarket = true;
	bool isInBlackSmith = false;

	int stepCount = 0;

	int semiTurnCount = 0;

	int level = 1;
	int templevel = 0;

	bool inCurrentCell = false;

	int lastCell = 0;
	int numberMovePlayer = 0;
	int numberMoveInterCell = 0;

	float timerTransitionBoardToFight = 0.0f;

	bool inCurrentBattle = false;

	sf::SoundBuffer stepBuffer;
	sf::Sound stepSound;

	bool bossWin = false;

};

#endif
