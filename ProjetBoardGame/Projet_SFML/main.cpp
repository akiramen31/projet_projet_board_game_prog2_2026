#include "Common.h"
#include "GameState.h"
#include "Player.hpp"
#include "Board.hpp"
#include "Enemy.hpp"

//#include "Equipment.hpp"

#include "BlackSmith.hpp"

void Load();
void PollEvent(MainData& mainData);
void Update(MainData& mainData);
void Draw(MainData& mainData);
void CleanUp();






int main()
{
	MainData mainData;
	mainData.window.setKeyRepeatEnabled(false);
	mainData.window.setFramerateLimit(60);
	srand(_getpid());

	Load();

	while (mainData.window.isOpen())
	{
		PollEvent(mainData);


		Update(mainData);


		Draw(mainData);

	}

	//CleanUp();
}




void Load()
{
	SetGameState(MENU);
}

void PollEvent(MainData& mainData)
{
	while (const std::optional event = mainData.window.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			mainData.window.close();
		}
	}

	switch (GetGameState())
	{
	case MENU:
		break;
	case GAME:
		Game::PollEvent(mainData.window);
		break;
	case GAME_OVER:
		break;
	}
}


void Update(MainData& _mainData)
{
	float dt = _mainData.clock.restart().asSeconds();

	switch (GetGameState())
	{
	case MENU:
		Menu::Update(_mainData.window, dt);
		break;
	case GAME:
		Game::Update(_mainData.window, dt);
		break;
	case GAME_OVER:
		GameOver::Update(dt);
		break;
	}
}

void Draw(MainData& _mainData)
{

	_mainData.window.clear(sf::Color(0,0,0));



	switch (GetGameState())
	{
	case MENU:
		Menu::Draw(_mainData.window);
		break;
	case GAME:
		Game::Draw(_mainData.window);
		break;
	case GAME_OVER:
		GameOver::Draw(_mainData.window);
		break;
	}
	_mainData.window.display();
}