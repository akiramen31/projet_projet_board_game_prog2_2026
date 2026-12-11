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
#ifndef TUTORIALMANAGER_HPP
#define TUTORIALMANAGER_HPP

#include "Common.h"

using namespace std;

class TutorialManager
{
public:
	TutorialManager();
	~TutorialManager();


private:

	sf::RectangleShape blackBackGround;
	sf::Sprite tutorialSprite;


	sf::Texture tutorialBlackSmithTexture;

	sf::Texture tutorialBattle1texture;
	sf::Texture tutorialBattle2Texture;

	std::vector<sf::Texture> textureBoardTuto;
	sf::Texture tutorialBoard1texture;
	sf::Texture tutorialBoard2texture;
	sf::Texture tutorialBoard3texture;

	sf::Texture market1Tutorial;
	sf::Texture market2Tutorial;

	std::vector<sf::Texture> textureEnemyTuto;
	sf::Texture tutorialGoblin;
	sf::Texture tutorialGoblinShaman;
	sf::Texture tutorialEnragedRat;
	sf::Texture tutorialSlimeBear;
	sf::Texture tutorialFirstBoss;
	sf::Texture tutorialSecondMiniBoss;
	sf::Texture tutorialFirstMiniBoss;
	sf::Texture tutorialSecondBoss;

};

#endif