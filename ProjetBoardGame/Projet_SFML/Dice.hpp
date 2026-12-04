#pragma once
#include "Common.h"
class Dice
{
public:
	Dice(AnimationManager _animation);
	~Dice();

	int GetDiceValue();
	void SubtractDiceValue(int _value);
	void GenerateRandomValue(int _minimum, int _maximum, int _forbiddenValue);

	int GetValue() { return value; };
	int GetLastValue() { return lastValue; };

	void Draw(sf::RenderWindow* _window);
	AnimationManager& GetAnimation() { return DiceSpriteAnimation; };


private:
	int value;
	int lastValue;
	int DesactivatedValue;
	AnimationManager DiceSpriteAnimation;

};


