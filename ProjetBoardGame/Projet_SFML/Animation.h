// Biggest part made by : Loris
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//
#pragma once
#ifndef ANIMATION_H
#define ANIMATION_H

//Made by Loris

#include "Common.h"

using namespace std;



class AnimationManager
{

public:

	

	//La classe contient son propre sprite et sa texture, c'est ce sprite qu'on utilise pour faire l'animation

	//Ici c'est le constructeur qui instancie le sprite en lui mettant une texture et initialise les membres de la classe
	AnimationManager(string _path, sf::Vector2f _pos, int _totalFrameByRow, int _totalLine, int _frameWidth, int _frameHeight, int _currentState, float _animationSpeed, bool _isPlaying, bool _isLooping);


	void SetNewAnimation(string _path, sf::Vector2f _pos, int _totalFrameByRow, int _totalLine, int _frameWidth, int _frameHeight, int _currentState, float _animationSpeed, bool _isPlaying, bool _isLooping);

	//Ici ce sont les methodes de la classe permettant de mettre à jour différents membres de la classe
	void SetNumberState(int _numberState) { currentState = _numberState; };
	void IsPlayingActivate(bool _isPlaying) { isPlaying = _isPlaying; };
	void IsLoopingActivate(bool _isLooping) { isLooping = _isLooping; };
	void SetAnimationSpeed(float _animationSpeed) { animationSpeed = _animationSpeed; };
	void SetCurrentFrame(int _currentFrame) { currentFrame = _currentFrame; };
	void SetCurrentState(int _state) { currentState = _state; };
	void SetTotalFrame(int _totalFrame) { totalFrameByRow = _totalFrame; };
	void SetTotalLine(int _totalLine) { totalLine = _totalLine; };
	void SetFrameWidth(float _frameWidth) { frameWidth = _frameWidth; };
	void SetFrameHeight(float _frameHeight) { frameHeight = _frameHeight; };


	//La fonction update à appeler dans la boucle while afin d'animer le sprite
	void UpdateAnimation(float _dt);

	//Méthodes récupérant les infos des membres de la classe
	sf::Sprite& GetSprite() { return sprite; };
	int GetTotalFrame() { return totalFrameByRow; };
	int GetCurrentFrame() { return currentFrame; };
	float GetAnimationSpeed() { return animationSpeed; };
	float GetAnimationTimer() { return animationTimer; };
	bool GetIsPlayingState() { return isPlaying; };
	bool GetIsLoopingState() { return isLooping; };
	int GetNumberState() { return currentState; };
	int GetCurrentState() { return currentState; };
	int GetFrameWidth() { return frameWidth; };
	int GetFrameHeight() { return frameHeight; };
	

	void Restart() { currentFrame = 0; animationTimer = 0.f; isPlaying = true; };

private:

	//nombre de frame dans le sprite réparti dans ces 2 variables
	//totalFrameByRow = frame par ligne
	//totalLine = nombre de ligne
	int totalFrameByRow;
	int totalLine;
	
	//Variables permettant l'update de l'animation
	int currentFrame = 0;
	float animationSpeed;
	float animationTimer = 0;
	bool isPlaying;
	bool isLooping;

	//se trouvant à l'etat actuelle (la ligne du spriteSheet)
	int currentState;

	sf::Texture texture;
	sf::Sprite sprite;

	int frameWidth;
	int frameHeight;

};



#endif 

//Loris End