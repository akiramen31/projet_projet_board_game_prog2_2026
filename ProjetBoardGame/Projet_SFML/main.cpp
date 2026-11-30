#include "Common.h"
#include "GameState.h"



void Load();
void PollEvent();
void Update(float _dt);
void Draw();
void CleanUp();

namespace MainData
{
	sf::RenderWindow window = { sf::VideoMode({ SCREEN_WIDTH, SCREEN_HEIGHT }), "SFML works!" };
	sf::Clock clock;
}

int main()
{
	Load();
    
    while (MainData::window.isOpen())
    {
		Update(2.f);




        MainData::window.clear();
        
		Draw();
		
		MainData::window.display();
    }
}

void Load()
{
	SetGameState(GAME);


}

void PollEvent()
{


}


void Update(float _dt)
{
	float dt = MainData::clock.restart().asSeconds();

	switch (GetGameState())
	{
	case MENU:
		Menu::Update(dt);
		break;
	case GAME:
		Game::Update(dt);
		break;
	case GAME_OVER:
		GameOver::Update(dt);
		break;
	}
}

void Draw()
{
	switch (GetGameState())
	{
	case MENU:
		Menu::Draw(MainData::window);
		break;
	case GAME:
		Game::Draw(MainData::window);
		break;
	case GAME_OVER:
		GameOver::Draw(MainData::window);
		break;
	}
}

