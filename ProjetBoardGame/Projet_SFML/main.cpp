#include "Common.h"
#include "GameState.h"
#include "Player.hpp"
#include "Board.hpp"
#include "Equipment.hpp"
void Load();
void PollEvent();
void Update();
void Draw();
void CleanUp();

namespace MainData
{
	sf::RenderWindow window = { sf::VideoMode({ SCREEN_WIDTH, SCREEN_HEIGHT }), "SFML works!" };
	sf::Clock clock;
}

int main()
{
	srand(_getpid());
	Load();
	Player* player = new Player(100, 10, "Assets/Enemy/Pawn.png");

	Equipment* EquipmentTest = new Equipment(SWORD, COMMON, 3, 20, 0, 0, 0, false, false);
	Equipment RandomEquipment = EquipmentTest->GenerateRandomEquipment();

	std::cout << "Type: " << RandomEquipment.GetType() << std::endl;
	std::cout << "Rarity: " << RandomEquipment.GetRarity() << std::endl;
	std::cout << "Damage: " << RandomEquipment.GetDamage() << std::endl;
	std::cout << "Number of cases: " << RandomEquipment.GetCaseSize() << std::endl;



	//Equipment* Sword2 = new Equipment(SWORD, RARE, 3, 20, 0, 0, 0, false, false);

	//player->SendToInventory(Sword);
	//player->SendToInventory(Sword2);
	//player->SetDamage(player->GetEquipmentFromInventory(0).GetDamage(), player->GetEquipmentFromInventory(1).GetDamage());
	//std::cout << player->GetDamage() << std::endl;



	while (MainData::window.isOpen())
	{
		while (const std::optional event = MainData::window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				MainData::window.close();
		}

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


