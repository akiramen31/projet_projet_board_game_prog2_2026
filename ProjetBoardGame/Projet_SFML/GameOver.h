#pragma once
#ifndef GAME_OVER_H
#define GAME_OVER_H

#include "Common.h"

namespace GameOver
{
	void Load();
	void Update(float _dt);
	void Draw(sf::RenderWindow& _window);
	void CleanUp();
}



#endif 