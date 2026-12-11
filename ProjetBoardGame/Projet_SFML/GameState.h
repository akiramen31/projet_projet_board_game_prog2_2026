#pragma once
#ifndef GAMESTATE_H
#define GAMESTATE_H

#include "Common.h"
#include "Menu.h"
#include "Game.h"
#include "GameOver.h"

typedef enum GameState
{
	MENU,
	GAME,
	GAME_OVER
} GameState;

GameState GetGameState();
void SetGameState(GameState _gameState);


#endif 