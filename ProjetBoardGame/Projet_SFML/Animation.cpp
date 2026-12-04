#include "Animation.h"

AnimationManager::AnimationManager(string _path, sf::Vector2f _pos, int _totalFrameByRow, int _totalLine, int _currentState, float _animationSpeed, bool _isPlaying, bool _isLooping) : texture(_path), sprite(texture)
{
	
	sprite.setPosition(_pos);

	totalFrameByRow = _totalFrameByRow;
	animationSpeed = _animationSpeed;
	isPlaying = _isPlaying;
	isLooping = _isLooping;
	currentState = _currentState;
	totalLine = _totalLine;

}


void AnimationManager::SetNewAnimation(string _path, sf::Vector2f _pos, int _totalFrameByRow, int _totalLine, int _currentState, float _animationSpeed, bool _isPlaying, bool _isLooping)
{
	texture.loadFromFile(_path);
	sprite.setTexture(texture);
	sprite.setPosition(_pos);
	totalFrameByRow = _totalFrameByRow;
	totalLine = _totalLine;
	currentState = _currentState;
	animationSpeed = _animationSpeed;
	isPlaying = _isPlaying;
	isLooping = _isLooping;
	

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