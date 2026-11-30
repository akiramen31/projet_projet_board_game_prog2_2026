#include "Animation.h"

AnimationManager::AnimationManager(string _path, sf::Vector2f _pos) : texture(_path), sprite(texture)
{
	sprite = AssetManager::CreateSprite(texture, _pos);
}

void AnimationManager::CreateAnimation(int _totalFrame, float _animationSpeed, bool _isPlaying, bool _isLooping, string _name, int _numberState, sf::Vector2f _pos)	
{
	totalFrame = _totalFrame;
	animationSpeed = _animationSpeed;
	isPlaying = _isPlaying;
	isLooping = _isLooping;
	numberState = _numberState;


}


void AnimationManager::UpdateAnimation(float _dt)
{

	if (isPlaying)
	{
		animationTimer += _dt;

		if (animationTimer > animationSpeed)
		{
			currentFrame++;

			if (currentFrame >= totalFrame)
			{
				currentFrame = 0;


			}

			animationTimer = 0.0f;

		}
	}

	sf::Vector2u getTexture = sprite.getTexture().getSize();

	sprite.setTextureRect({ { (int)((getTexture.x / totalFrame) * currentFrame), (int)(numberState * (getTexture.y / totalFrame)) },{ (int)(getTexture.x / totalFrame), (int)(getTexture.x / totalFrame)} });


}