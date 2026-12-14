// Entirely made by : Alice
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//

#include "TutorialManager.hpp"

TutorialManager::TutorialManager() : tutorialBoard1texture("tutorialBoard1texture.png"), tutorialSprite(tutorialBoard1texture),
									 tutorialBoard2texture("tutorialBoard2texture.png"),
									 tutorialBoard3texture("tutorialBoard3texture.png"),
									 market1Tutorial("market1Tutorial.png"),
								     market2Tutorial("market2Tutorial.png"),
									 tutorialBlackSmithTexture("tutorialBlackSmithTexture.png"),
									 tutorialGoblin("tutorialGoblin.png"),
									 tutorialGoblinShaman("tutorialGoblinShaman.png"),
									 tutorialEnragedRat("tutorialEnragedRat.png"),
									 tutorialSlimeBear("tutorialSlimeBear.png"),
									 tutorialFirstBoss("tutorialFirstBoss.png"),
									 tutorialSecondBoss("tutorialSecondBoss.png"),
									 tutorialFirstMiniBoss("tutorialFirstMiniBoss.png"),
									 tutorialSecondMiniBoss("tutorialSecondMiniBoss.png"),
									 tutorialBattle1texture("tutorialBattle1texture.png"),
									 tutorialBattle2Texture("tutorialBattle2Texture.png")

{
	if (!tutorialBoard1texture.loadFromFile("tutorialBoard1texture.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}
	if (!tutorialBoard2texture.loadFromFile("tutorialBoard2texture.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}
	if (!tutorialBoard3texture.loadFromFile("tutorialBoard3texture.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}
	if (!market1Tutorial.loadFromFile("market1Tutorial.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}
	if (!market2Tutorial.loadFromFile("market2Tutorial.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}
	if (!tutorialBlackSmithTexture.loadFromFile("tutorialBlackSmithTexture.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}
	if (!tutorialGoblin.loadFromFile("tutorialGoblin.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}
	if (!tutorialGoblinShaman.loadFromFile("tutorialGoblinShaman.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}	
	if (!tutorialEnragedRat.loadFromFile("tutorialEnragedRat.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}
	if (!tutorialSlimeBear.loadFromFile("tutorialSlimeBear.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}
	if (!tutorialFirstBoss.loadFromFile("tutorialFirstBoss.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}
	if (!tutorialSecondMiniBoss.loadFromFile("tutorialSecondMiniBoss.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}	
	if (!tutorialFirstMiniBoss.loadFromFile("tutorialFirstMiniBoss.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}
	if (!tutorialSecondBoss.loadFromFile("tutorialSecondBoss.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}
	if (!tutorialBattle1texture.loadFromFile("tutorialBattle1texture.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}
	if (!tutorialBattle2Texture.loadFromFile("tutorialBattle2Texture.png"))
	{
		std::cout << "Error loading texture" << std::endl;
	}


}

TutorialManager::~TutorialManager()
{}