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

private:
	AnimationManager cursorSpriteAnimation;
	int EnemyLock = 0;
	bool Show = false;
};

#endif // !CURSOR_HPP
