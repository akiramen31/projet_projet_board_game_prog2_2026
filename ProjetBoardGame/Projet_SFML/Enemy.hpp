#ifndef ENEMY_H
#define ENEMY_H

#include "Common.h"

typedef enum EnemyType
{
	GOBELIN_KIKI,
	RAT,
	SLIME

}EnemyType;

typedef struct BattleScene
{
	sf::Texture texture;
	sf::Sprite sprite;

	BattleScene(string _path) : texture(_path), sprite(texture) {};


}BattleScene;



class EnemyClass
{
public:

	

	//Constructeur de création de l'ennemi
	EnemyClass(AnimationManager& _animation, int _hp, int _maxHp, int _damage, int _drop);
	~EnemyClass();

	int GetHp() { return hp; };
	int GetMaxHp() { return maxHp; };

	AnimationManager& GetAnimation() { return *spriteAnimation; };

	//Gestion des hp de l'ennemi
	void SetHp(int _hp) { hp = _hp; };
	void TakeOffHp(int _hp) { hp -= _hp; };
	void AddHp(int _hp) { hp += hp; };


	int GetDamage() { return damage; };
	void SetDamage(int _damage) { damage = _damage; };

	void ActivateFight(bool _activate) { enemyInFight = _activate; };

	void ActiveDeadEnemy(bool _dead) { enemyDead = _dead; };

	int DropCoins(){ return maxHp * 0.80f; };

	void Update(float _dt);
	void Draw(sf::RenderWindow& _window);



protected:


	AnimationManager* spriteAnimation;
	int hp;
	int maxHp;

	int damage;

	int dropCoins;

	bool enemyDead = false;
	bool enemyInFight = false;


private:



};

typedef enum BossType
{



}BossType;


class Boss : public EnemyClass
{
public:


	void Update(float _dt);
	void Draw(sf::RenderWindow& _window);

	
	

private:



};




#endif 