#include "Enemy.hpp"

EnemyClass::EnemyClass(AnimationManager& _animation, int _hp, int _maxHp, int _damage, int _drop)
{
	spriteAnimation = &_animation;
	hp = _hp;
	maxHp = _maxHp;
	damage = _damage;
	dropCoins = _drop;

}

EnemyClass::~EnemyClass()
{


}

void EnemyClass::Update(float _dt)
{
	
	spriteAnimation->UpdateAnimation(_dt);

}

void EnemyClass::Draw(sf::RenderWindow& _window)
{

	_window.draw(spriteAnimation->GetSprite());

}

