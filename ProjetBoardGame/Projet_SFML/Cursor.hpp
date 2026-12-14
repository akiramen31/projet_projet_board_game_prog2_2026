// Entirely made by : Alice
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//

#pragma once
#ifndef CURSOR_HPP
#define CURSOR_HPP

#include "Common.h"

class Cursor
{
public:
	Cursor(AnimationManager _animation);
	~Cursor();
	AnimationManager& GetAnimation() { return cursorSpriteAnimation; };
	int GetWhoIsLock() { return EnemyLock; };
	void SetWhoIsLock(int _lockIndex) { EnemyLock = _lockIndex; };
	void SetActiveOrNot(bool _isActive) { Show = _isActive; };

	void Draw(sf::RenderWindow& _window);
	void Update(float _dt);

	bool Show = false;
	int EnemyLock = 2;
private:
	AnimationManager cursorSpriteAnimation;
};

#endif // !CURSOR_HPP
