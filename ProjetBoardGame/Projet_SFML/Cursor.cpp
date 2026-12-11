#include "Cursor.hpp"

Cursor::Cursor(AnimationManager _animation) : cursorSpriteAnimation(_animation)
{

}

Cursor::~Cursor()
{}

void Cursor::Draw(sf::RenderWindow& _window)
{
	_window.draw(cursorSpriteAnimation.GetSprite());
}

void Cursor::Update(float _dt)
{
	cursorSpriteAnimation.UpdateAnimation(_dt);
}

