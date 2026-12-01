#include "GameState.h"


GameState gameState = GAME;


GameState GetGameState()
{
	return gameState;
}

void SetGameState(GameState _gameState)
{
	
	switch(gameState)
	{
		case MENU:
			Menu::CleanUp();
			break;
		case GAME:
			Game::CleanUp();
			break;
		case GAME_OVER:
			GameOver::CleanUp();
			break;
	}

	gameState = _gameState;

	switch (gameState)
	{
	case MENU:
		Menu::Load();
		break;
	case GAME:
		Game::Load();
		break;
	case GAME_OVER:
		GameOver::Load();
		break;
	}
}