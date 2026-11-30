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

	AnimationManager* animation = new AnimationManager("Assets/Pawn.png", {SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2});
	
	animation->CreateAnimation(8, 0.2f, true, true, "DiceSheet", 0, { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 });
    
    while (MainData::window.isOpen())
    {
		Update(2.f);

		animation->UpdateAnimation(0.016f);

        MainData::window.clear();
        
		Draw();
		
		MainData::window.draw(animation->GetSprite());
		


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

