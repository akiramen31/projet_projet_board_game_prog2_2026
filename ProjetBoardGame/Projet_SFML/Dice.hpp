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
#ifndef DICE_HPP
#define DICE_HPP
//Entirely made by Kilian other then "int DeactivatedValueTurnLeft;"
#include "Common.h"
class Dice
{
public:
	Dice(AnimationManager _animation);
	~Dice();

	//Basuc getters and setters for the dice's attributes, allowing for retrieval and modification of its properties such as value, last value, deactivated value, and deactivated value turn left.
	int GetDiceValue();
	void SubtractDiceValue(int _value);
	void GenerateRandomValue(int _minimum, int _maximum, int _forbiddenValue);

	void SetDeactivatedValue(int _value) { DeactivatedValue = _value; DeactivatedValueTurnLeft = 2; };

	int GetValue() { return value; };
	int GetLastValue() { return lastValue; };
	void Draw(sf::RenderWindow* _window);
	AnimationManager& GetAnimation() { return DiceSpriteAnimation; };


private:
	int value;
	int lastValue;
	int DeactivatedValue;
	int DeactivatedValueTurnLeft;
	AnimationManager DiceSpriteAnimation;
};

#endif