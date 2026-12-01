#include "Common.h"
#include "GameState.h"


#include "Board.hpp"
#include "Character.hpp"

sf::Color randomcolor();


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
	
	Board board(MainData::window.getSize());
	srand((unsigned)time(nullptr));
	Character* character = new Character(100, 20);


	sf::RenderWindow window(sf::VideoMode({ 1500, 1000 }), "SFML works!");


	std::cout << character->GetDamage() << std::endl;
	std::cout<<character->GetHP()<< std::endl;


    while (MainData::window.isOpen())
    {
		while (const std::optional event = MainData::window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				MainData::window.close();
		}
		
		
		
   

		Update(2.f);

		

        MainData::window.clear();
        
			Draw();
			
		sf::RectangleShape rect(sf::Vector2f(60.f, 60.f));
		rect.setFillColor(sf::Color::Green);
		rect.setRotation(sf::degrees(45.f));
		board.draw(MainData::window, rect);

		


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


