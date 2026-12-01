#ifndef GAME_H
#define GAME_H

#include "Common.h"

namespace Game
{
	void Load();
	void Update(float _dt);
	void Draw(sf::RenderWindow& _window);
	void CleanUp();
}





#endif 