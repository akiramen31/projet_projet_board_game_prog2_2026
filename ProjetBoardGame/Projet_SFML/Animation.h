#ifndef ANIMATION_H
#define ANIMATION_H

#include "Common.h"

using namespace std;



class AnimationManager
{

public:

	AnimationManager(string _path, sf::Vector2f);

	void CreateAnimation(int _totalFrame, float _animationSpeed, bool _isPlaying, bool _isLooping, string _name, int _numberState, sf::Vector2f _pos);

	void UpdateAnimation(float _dt);

	sf::Sprite& GetSprite() { return sprite; };


private:
	int totalFrame;
	int currentFrame = 0;
	float animationSpeed;
	float animationTimer = 0;

	bool isPlaying;
	bool isLooping;

	int numberState;

	sf::Texture texture;
	sf::Sprite sprite;

};



#endif 