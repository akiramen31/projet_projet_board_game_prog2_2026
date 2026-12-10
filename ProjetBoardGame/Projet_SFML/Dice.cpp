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

//void Dice::DisplayDiceValue(float _dt, bool _condition)
//{
//	IncrementeTimerDice(_dt);
//
//	if (_condition)
//	{
//		if (GetTimerDice() > 1.5f)
//		{
//			IncrementeTimerDice(-GetTimerDice());
//		}
//
//	}
//
//
//	if (GetTimerDice() < 0.1f)
//	{
//		SetPlayAnimationDice(true);
//	}
//
//
//	if (GetPlayAnimationState())
//	{
//		DiceSpriteAnimation.UpdateAnimation(_dt);
//
//		if (GetTimerDice() > 1.5f)
//		{
//			int forbidden = GetLastValue();
//
//			if (!forbidden)
//			{
//				forbidden = 1;
//			}
//
//			GenerateRandomValue(1, 6, forbidden);
//
//			SetPlayAnimationDice(false);
//			DiceSpriteAnimation.SetCurrentFrame(GetDiceValue(GetValue()));
//			DiceSpriteAnimation.UpdateAnimation(0.0000001f);
//
//		}
//
//	}
//
//
//
//}

void Dice::DisplayDiceValue(float _dt, bool _condition)
{
	//int state = 0;
	//int numberFrame = 8;

	IncrementeTimerDice(_dt);

	if (_condition && DiceSpriteAnimation.GetIsPlayingState())
	{
		if (GetTimerDice() > 1.5f)
		{
			IncrementeTimerDice(-GetTimerDice());
			cout << "Désincrémentation du timer" << endl;
		}

	}
	else if (GetTimerDice() > 3.5f && GetTimerDice() < 3.6f && !DiceSpriteAnimation.GetIsPlayingState())
	{
		DiceSpriteAnimation.IsPlayingActivate(true);
		DiceSpriteAnimation.SetCurrentState(0);
		DiceSpriteAnimation.SetTotalFrame(8);
		cout << "remise du is looping" << endl;

		
	}


	if (GetTimerDice() < 0.1f)
	{
		SetPlayAnimationDice(true);
		cout << "RELANCE L'ANIMATION" << endl;

	}



	if (GetPlayAnimationState())
	{
		if (DiceSpriteAnimation.GetCurrentState() != 1)
		{
			DiceSpriteAnimation.SetCurrentState(1);
			DiceSpriteAnimation.SetTotalFrame(3);
		}

		if (GetTimerDice() > 1.5f)
		{
			int forbidden = GetLastValue();

			if (!forbidden)
			{
				forbidden = 1;
			}

			GenerateRandomValue(1, 6, forbidden);



			DiceSpriteAnimation.SetCurrentState(GetValue() + 1);
			
			if (DiceSpriteAnimation.GetCurrentFrame() == 2)
			{
				cout << DiceSpriteAnimation.GetCurrentFrame() << endl;
				DiceSpriteAnimation.IsPlayingActivate(false);
				SetPlayAnimationDice(false);
				cout << "Mettre le isLooping en false" << endl;
			}
		}

	}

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
	case 1:
		return 3;
	case 2:
		return 2;
	case 3:
		return 0;
	case 4:
		return 1;
	case 5:
		return 4;
	case 6:
		return 5;
	default:
		return 0;
	}

}

