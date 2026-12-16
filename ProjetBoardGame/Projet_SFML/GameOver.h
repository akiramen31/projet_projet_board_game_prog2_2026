#pragma once
#ifndef GAME_OVER_H
#define GAME_OVER_H

#include "Common.h"

namespace GameOver
{
	void Load();
	void Update(sf::RenderWindow& _window,float _dt);
	void PollEvent(sf::RenderWindow& _window);
	void Draw(sf::RenderWindow& _window);
	void CleanUp();
}



#endif 