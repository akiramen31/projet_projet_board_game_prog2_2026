#include "Animation.h"

AnimationManager::AnimationManager(string _path, sf::Vector2f _pos) : texture(_path), sprite(texture)
{
	
	sprite.setPosition(_pos);


}

void AnimationManager::CreateAnimation(int _totalFrameByRow, int _totalLine, int _currentState, float _animationSpeed, bool _isPlaying, bool _isLooping, string _name)
{
	totalFrameByRow = _totalFrameByRow;
	animationSpeed = _animationSpeed;
	isPlaying = _isPlaying;
	isLooping = _isLooping;
	currentState = _currentState;
	totalLine = _totalLine;

	

}


void AnimationManager::UpdateAnimation(float _dt)
{

	if (isPlaying)
	{
		animationTimer += _dt;

		if (animationTimer > animationSpeed)
		{
			currentFrame++;

			if (currentFrame >= totalFrameByRow)
			{
				if (isLooping)
				{
					currentFrame = 0;
				}
				else
				{
					currentFrame--;
					isPlaying = false;
				}

			}

			animationTimer = 0.0f;

		}
	}

	sf::Vector2u getTexture = sprite.getTexture().getSize();

	sprite.setTextureRect({ { (int)((getTexture.x / totalFrameByRow) * currentFrame), (int)(currentState * (getTexture.y / totalLine)) },{ (int)(getTexture.x / totalFrameByRow), (int)(getTexture.y / totalLine)} });


}