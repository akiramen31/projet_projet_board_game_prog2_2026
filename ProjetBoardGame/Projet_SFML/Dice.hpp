// made by : Kilian and Loris see the delimitation
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//

#pragma once

//Entirely made by Kilian other then "int DeactivatedValueTurnLeft;"
#include "Common.h"



enum DiceValue
{
	THREE,
	FOUR,
	TWO,
	ONE,
	FIVE,
	SIX
};


class Dice
{
public:
	Dice(AnimationManager _animation, bool _diceActivate);
	~Dice();

	//Basuc getters and setters for the dice's attributes, allowing for retrieval and modification of its properties such as value, last value, deactivated value, and deactivated value turn left.
	int GetDiceValue();
	void SubtractDiceValue(int _value);
	void GenerateRandomValue(int _minimum, int _maximum);

	void DisplayDiceValue(float _dt, bool _condition);

	void SetDeactivatedValue(int _value) { DeactivatedValue = _value; DeactivatedValueTurnLeft = 2; };
	int GetDeactivatedValue() { return DeactivatedValue; };
	int GetDeactivatedValueTurnleft() { return DeactivatedValueTurnLeft; };
	int GetValue() { return value; };
	int GetLastValue() { return lastValue; };

	void Update(float _dt, sf::Vector2f _pos, bool _playAnimationCondition);
	void Draw(sf::RenderWindow& _window);
	AnimationManager& GetAnimation() { return DiceSpriteAnimation; };

	bool GetPlayAnimationState() { return playAnimation; };
	float GetTimerDice() { return timerDice; };

	void SetPlayAnimationDice(bool _state) { playAnimation = _state; };
	void IncrementeTimerDice(float _dt) { timerDice += _dt; };

	int GetDiceValue(int _currentFrame);

	bool GetDiceActivate() { return diceActivate; };
	void SetDiceActivate(bool _diceActivate) { diceActivate = _diceActivate; };

private:
	int value;
	int lastValue = 0;
	int DeactivatedValue;
	int DeactivatedValueTurnLeft;
	AnimationManager DiceSpriteAnimation;
	float timerDice = 2.0f;
	bool playAnimation = false;

	sf::SoundBuffer diceRollBuffer;
	sf::Sound diceRollSound;

	bool diceActivate;

};

