#include "Common.h"
#include "GameState.h"
#include "Player.hpp"
#include "Board.hpp"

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

	Load();
	Player* player = new Player(100, 10, "Assets/Enemy/Pawn.png");

	while (mainData.window.isOpen())
	{
		PollEvent(mainData);


		Update(mainData);
		Draw(mainData);
	}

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
	_mainData.window.clear();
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