// Biggest part made by : Akira
//
// Modification by :
//	- modification :
//
// Modification by :
//	- modification :
// 
//

#include "Menu.h"

sf::Texture PlayButtonTexture("Assets/Title_Button_Play.png");
sf::Texture ExitButtonTexture("Assets/Title_Button_Exit.png");
sf::Texture BGTexture("Assets/Background/Illustration_Titlescreen.png");
sf::Texture TitleTexture("Assets/Title_Game.png");
sf::Sprite PlayButton(PlayButtonTexture);
sf::Sprite ExitButton(ExitButtonTexture);
sf::Sprite BGSprite(BGTexture);
sf::Sprite TitleSprite(TitleTexture);

sf::View viewCamera(sf::FloatRect({ 0.f, 0.f }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }));

void Menu::Load()
{
	PlayButton = AssetManager::CreateSprite(PlayButtonTexture, sf::Vector2f(0, 0), sf::Vector2f(0, 0), sf::Vector2f(1, 1));
	ExitButton = AssetManager::CreateSprite(ExitButtonTexture, sf::Vector2f(0, 0), sf::Vector2f(0, 0), sf::Vector2f(1, 1));
	BGSprite = AssetManager::CreateSprite(BGTexture, sf::Vector2f(0, 0), sf::Vector2f(0, 0), sf::Vector2f(1, 1));
	TitleSprite = AssetManager::CreateSprite(TitleTexture, sf::Vector2f(0, 0), sf::Vector2f(0, 0), sf::Vector2f(1, 1));


	PlayButton.setTextureRect(sf::IntRect({ 0, 0 }, { 80, 40 }));
	ExitButton.setTextureRect(sf::IntRect({ 0, 0 }, { 80, 40 }));

	PlayButton.setOrigin(sf::Vector2f(40, 20));
	ExitButton.setOrigin(sf::Vector2f(40, 20));
	BGSprite.setOrigin(sf::Vector2f(240, 135));
	TitleSprite.setOrigin(sf::Vector2f(72, 88));

	BGSprite.setPosition(sf::Vector2f(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2));

	sf::Vector2f position = BGSprite.getGlobalBounds().getCenter();
	sf::Vector2f shifted = sf::Vector2f(0.f, 50.f);
	sf::Vector2f shifted2 = sf::Vector2f(50.f, 0.f);

	TitleSprite.setPosition(position);
	PlayButton.setPosition(position + shifted - shifted2);
	ExitButton.setPosition(position + shifted + shifted2);

	viewCamera.setCenter(sf::Vector2f(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2));
}

void Menu::PollEvent(sf::RenderWindow& _window)
{
	while (const std::optional event = _window.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			_window.close();
		}
		else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
		{
			if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
			{
				_window.close();
			}
		}
	}
}


void Menu::Update(sf::RenderWindow& _window, float _dt)
{

	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	//std::cout << "pos in window" << pixelPos.x << " " << pixelPos.y << std::endl;
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);
	//std::cout << "pos in word" << worldPos.x << " " << worldPos.y << std::endl;

	if (PlayButton.getGlobalBounds().contains(worldPos))
	{
		PlayButton.setTextureRect(sf::IntRect({ 0, 40 }, { 80, 40 }));

		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
		{
			PlayButton.setTextureRect(sf::IntRect({ 0, 80 }, { 80, 40 }));
			SetGameState(GAME);
		}
	}
	else
	{
		PlayButton.setTextureRect(sf::IntRect({ 0, 0 }, { 80, 40 }));
	}

	if (ExitButton.getGlobalBounds().contains(worldPos))
	{
		ExitButton.setTextureRect(sf::IntRect({ 0, 40 }, { 80, 40 }));
		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
		{
			ExitButton.setTextureRect(sf::IntRect({ 0, 80 }, { 80, 40 }));
			_window.close();
		}
	}
	else
	{
		ExitButton.setTextureRect(sf::IntRect({ 0, 0 }, { 80, 40 }));
	}
}


void Menu::Draw(sf::RenderWindow& _window)
{
	_window.draw(BGSprite);
	_window.draw(TitleSprite);
	_window.draw(PlayButton);
	_window.draw(ExitButton);
	_window.setView(viewCamera);
}

void Menu::CleanUp()
{

}