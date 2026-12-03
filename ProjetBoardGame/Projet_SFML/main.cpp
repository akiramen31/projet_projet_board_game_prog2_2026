#include "Common.h"
#include "GameState.h"
#include "Player.hpp"
#include "Board.hpp"
#include "Enemy.hpp"

void Load();
void PollEvent();
void Update();
void Draw();
void CleanUp();


AnimationManager anim = AnimationManager("Assets/Enemy/Pawn.png", { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2}, 8, 4, 0, 1.f, true, true, "Enemy");

EnemyClass* enemy = new EnemyClass(anim, 100, 100, 20, enemy->DropCoins());


namespace MainData
{
	sf::RenderWindow window = { sf::VideoMode({ SCREEN_WIDTH, SCREEN_HEIGHT }), "SFML works!" };
	sf::Clock clock;
}

int main()
{
	Load();


	enemy->GetAnimation().GetSprite().setScale({ 10.f, 10.f });
	

	while (MainData::window.isOpen())
	{
		while (const std::optional event = MainData::window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				MainData::window.close();
		}

		enemy->Update(0.016f);

		Update();


		Draw();
		
	
		
	}

	//CleanUp();

	

}

void Load()
{
	SetGameState(GAME);
}

void PollEvent()
{


}


void Update()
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
	MainData::window.clear();

	MainData::window.draw(enemy->GetAnimation().GetSprite());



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
	MainData::window.display();
}


