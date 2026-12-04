#include "Common.h"
#include "GameState.h"
#include "Player.hpp"
#include "Board.hpp"
#include "Equipment.hpp"
#include "EquippedInventory.hpp"
#include "Enemy.hpp"

//#include "Equipment.hpp"

#include "Forge.hpp"

sf::Color randomcolor();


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
	srand(_getpid());


	Board board(MainData::window.getSize());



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
			
			forge->DrawForge(MainData::window);


		sf::RectangleShape rect(sf::Vector2f(60.f, 60.f));
		rect.setFillColor(sf::Color::Green);
		rect.setRotation(sf::degrees(45.f));
		board.draw(MainData::window, rect);

		


	//Equipment* Sword2 = new Equipment(SWORD, RARE, 3, 20, 0, 0, 0, false, false);

	//player->SendToInventory(Sword);
	//player->SendToInventory(Sword2);
	//player->SetDamage(player->GetEquipmentFromInventory(0).GetDamage(), player->GetEquipmentFromInventory(1).GetDamage());
	//std::cout << player->GetDamage() << std::endl;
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