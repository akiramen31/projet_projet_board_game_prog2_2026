#ifndef MENU_H
#define MENU_H

#include "Common.h"

namespace Menu
{
	void Load();
	void Update(sf::RenderWindow& _window, float _dt);
	void Draw(sf::RenderWindow& _window);
	void CleanUp();
	bool IsPositonInRect(sf::FloatRect rect, sf::Vector2f pos);
}




#endif 