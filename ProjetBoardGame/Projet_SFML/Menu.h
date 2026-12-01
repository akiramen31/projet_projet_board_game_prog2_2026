#ifndef MENU_H
#define MENU_H

#include "Common.h"


namespace Menu
{
	void Load();
	void Update(float _dt);
	void Draw(sf::RenderWindow& _window);
	void CleanUp();
}



#endif 