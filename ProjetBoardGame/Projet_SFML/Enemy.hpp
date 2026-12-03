#ifndef ENEMY_H
#define ENEMY_H

#include "Common.h"


class Enemy
{
public:

	Enemy(string _path, sf::Vector2f _pos, AnimationManager _animation, int _hp, int _maxHp, int _damage);
	~Enemy();

	int GetHp() { return hp; };
	int GetMaxHp() { return maxHp; };

	AnimationManager& GetSprite() { return *sprite; };


	//Gestion des hp de l'ennemi
	void SetHp(int _hp) { hp = _hp; };
	void TakeOffHp(int _hp) { hp -= _hp; };
	void AddHp(int _hp) { hp += hp; };


	int GetDamage() { return damage; };
	void SetDamage(int _damage) { damage = _damage; };


	void Update(float _dt);
	void Draw(sf::RenderWindow& _window);


private:

	AnimationManager* sprite;
	sf::Texture texture;

	int hp;
	int maxHp;

	int damage;



};

class Boss : public Enemy
{



};


#endif 