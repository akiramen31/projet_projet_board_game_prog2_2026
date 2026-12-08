// made by : Kilian and Loris see the delimitation
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//

#include "Dice.hpp"

//Entirely made by Kilian

Dice::Dice(AnimationManager _animation) : DiceSpriteAnimation(_animation)
{
	value = 0;
	lastValue = 0;
	DeactivatedValue = 0;
	DeactivatedValueTurnLeft = 0;
}

Dice::~Dice()
{
}

int Dice::GetDiceValue()
{
	return value;
}


// Function to subtract a specified value from the current dice value, allowing for adjustments to the dice's outcome based on game mechanics or player actions.
void Dice::GenerateRandomValue(int _minimum, int _maximum, int _forbiddenValue)
{
	DeactivatedValue = _forbiddenValue;
	if (_forbiddenValue < 0)
	{
		value = rand() % (_maximum - _minimum + 1) + _minimum;
	}
	else
	{
		do
		{
			value = rand() % (_maximum - _minimum + 1) + _minimum;

		} while (value == _forbiddenValue);
	}

}

void Dice::Update(float _dt)
{
	DiceSpriteAnimation.UpdateAnimation(_dt);
}




void Dice::Draw(sf::RenderWindow& _window)
{
	_window.draw(DiceSpriteAnimation.GetSprite());

}
// end of Kilian work



int Dice::GetDiceValue(int _currentFrame)
{
	switch (_currentFrame)
	{
	case 0:
		return 3;
	case 1:
		return 4;
	case 2:
		return 2;
	case 3:
		return 1;
	case 4:
		return 5;
	case 5:
		return 6;
	}

}

