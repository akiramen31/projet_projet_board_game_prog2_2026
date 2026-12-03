#include "Enemy.hpp"

Enemy::Enemy(string _path, sf::Vector2f _pos, AnimationManager _animation, int _hp, int _maxHp, int _damage) : texture(_path)
{
	sprite = new AnimationManager(_animation);

}

Enemy::~Enemy()
{
	delete &sprite;
	delete& texture;
	delete& hp;
	delete& maxHp;
	delete& damage;

}

void Enemy::Update(float _dt)
{
	
	sprite->UpdateAnimation(_dt);

}

void Enemy::Draw(sf::RenderWindow& _window)
{

	_window.draw(sprite->GetSprite());

}

