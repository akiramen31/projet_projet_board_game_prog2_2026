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

	PlayButton = AssetManager::CreateSprite(PlayButtonTexture, sf::Vector2f(SCREEN_WIDTH / 8, SCREEN_HEIGHT / 8 - 64), sf::Vector2f(32, 16), {1.f, 1.f});
	PlayButton.setTextureRect(sf::IntRect({ 0, 0 }, { 64, 32 }));

	ExitButton = AssetManager::CreateSprite(ExitButtonTexture, sf::Vector2f(SCREEN_WIDTH / 8, SCREEN_HEIGHT / 8 + 64), sf::Vector2f(32, 16), {1.f, 1.f});
	ExitButton.setTextureRect(sf::IntRect({ 0, 32 }, { 64, 32 }));

	viewCamera.setCenter(sf::Vector2f(SCREEN_WIDTH / 8, SCREEN_HEIGHT / 8));
}


void Menu::Update(sf::RenderWindow& _window, float _dt)
{

	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	//std::cout << "pos in window" << pixelPos.x << " " << pixelPos.y << std::endl;
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);
	//std::cout << "pos in word" << worldPos.x << " " << worldPos.y << std::endl;

	//_window.mapPixelToCoords(mousePos);

	//if (Menu::IsPositonInRect(PlayButton.getGlobalBounds(), worldPos))
	//{
	//	std::cout << "cccccccccccccc" << std::endl;
	//}
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
	{
		//std::cout << "bbbbbbbbbbbbb" << std::endl;
		if (Menu::IsPositonInRect(PlayButton.getGlobalBounds(), worldPos))
		{
			//std::cout << "aaaaaaaaaaaaaaa" << std::endl;
			SetGameState(GAME);
		}
		if (Menu::IsPositonInRect(ExitButton.getGlobalBounds(), worldPos))
		{
			_window.close();
		}
	}
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
	{
		//_window.close();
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

bool Menu::IsPositonInRect(sf::FloatRect rect, sf::Vector2f pos)
{
	return rect.contains(pos);
}
