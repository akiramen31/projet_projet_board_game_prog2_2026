// Biggest part made by : Akira
//
// Modification by :
//	- modification :
//
// Modification by :
//	- modification :
// 
//

#pragma once
#ifndef MENU_H
#define MENU_H

#include "Common.h"

namespace Menu
{
	void Load();
	void PollEvent(sf::RenderWindow& _window);
	void Update(sf::RenderWindow& _window, float _dt);
	void Draw(sf::RenderWindow& _window);
	void CleanUp();
}




#endif 