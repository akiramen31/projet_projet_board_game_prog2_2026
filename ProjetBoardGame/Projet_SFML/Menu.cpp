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

sf::Texture PlayButtonTexture("Assets/MenuButton.png");
sf::Texture ExitButtonTexture("Assets/MenuButton.png");
sf::Sprite PlayButton(PlayButtonTexture);
sf::Sprite ExitButton(ExitButtonTexture);
sf::View viewCamera(sf::FloatRect({ 0.f, 0.f }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }));

void Menu::Load()
{
	PlayButton.setTexture(PlayButtonTexture);
	ExitButton.setTexture(ExitButtonTexture);

	PlayButton = AssetManager::CreateSprite(PlayButtonTexture, sf::Vector2f(SCREEN_WIDTH / 8, SCREEN_HEIGHT / 8 - 64), sf::Vector2f(32, 16), { 1.f, 1.f });
	PlayButton.setTextureRect(sf::IntRect({ 0, 0 }, { 64, 32 }));

	ExitButton = AssetManager::CreateSprite(ExitButtonTexture, sf::Vector2f(SCREEN_WIDTH / 8, SCREEN_HEIGHT / 8 + 64), sf::Vector2f(32, 16), { 1.f, 1.f });
	ExitButton.setTextureRect(sf::IntRect({ 0, 32 }, { 64, 32 }));

	viewCamera.setCenter(sf::Vector2f(SCREEN_WIDTH / 8, SCREEN_HEIGHT / 8));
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

	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
	{
		if (PlayButton.getGlobalBounds().contains(worldPos))
		{
			SetGameState(GAME);
		}
		if (ExitButton.getGlobalBounds().contains(worldPos))
		{
			_window.close();
		}
	}
}


void Menu::Draw(sf::RenderWindow& _window)
{
	_window.draw(PlayButton);
	_window.draw(ExitButton);
	_window.setView(viewCamera);
}

void Menu::CleanUp()
{

}