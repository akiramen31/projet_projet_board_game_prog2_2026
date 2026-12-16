#include "GameOver.h"

sf::Texture backgroundTexture("Assets/Background/Illustration_Titlescreen_Night.png");
sf::Sprite backgroundSprite(backgroundTexture);

sf::Texture backgroundVignetteTexture("Assets/Background/GameOver_vignette.png");
sf::Sprite backgroundVignetteSprite(backgroundVignetteTexture);

sf::Texture gameOverTexture("Assets/GameOver.png");
sf::Sprite gameOverSprite(gameOverTexture);

sf::Texture backToMenuTexture("Assets/Title_Button_Back.png");
sf::Sprite backToMenuSprite(backToMenuTexture);

sf::View viewCameraMenu(sf::FloatRect({ 0.f, 0.f }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }));

void GameOver::Load()
{
	backgroundSprite = AssetManager::CreateSprite(backgroundTexture, sf::Vector2f(0, 0), sf::Vector2f(0, 0), sf::Vector2f(1, 1));
	backgroundVignetteSprite = AssetManager::CreateSprite(backgroundVignetteTexture, sf::Vector2f(0, 0), sf::Vector2f(0, 0), sf::Vector2f(1, 1));
	gameOverSprite = AssetManager::CreateSprite(gameOverTexture, sf::Vector2f(250, 100), sf::Vector2f(77, 40), sf::Vector2f(1, 1));

	backToMenuSprite = AssetManager::CreateSprite(backToMenuTexture, sf::Vector2f(0, 0), sf::Vector2f(0, 0), sf::Vector2f(1, 1));
	sf::Vector2f position = backgroundSprite.getGlobalBounds().getCenter();
	sf::Vector2f shifted = sf::Vector2f(0.f, 50.f);
	sf::Vector2f shifted2 = sf::Vector2f(50.f, 0.f);

	backToMenuSprite.setTextureRect(sf::IntRect({ 0, 0 }, { 80, 40 }));
	backToMenuSprite.setOrigin(sf::Vector2f(40, 20));

	backToMenuSprite.setPosition(sf::Vector2f(240, 190));



}

void GameOver::Update(sf::RenderWindow& _window,float _dt)
{
	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	//std::cout << "pos in window" << pixelPos.x << " " << pixelPos.y << std::endl;
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);
	//std::cout << "pos in word" << worldPos.x << " " << worldPos.y << std::endl;

	if (backToMenuSprite.getGlobalBounds().contains(worldPos))
	{
		backToMenuSprite.setTextureRect(sf::IntRect({ 0, 40 }, { 80, 40 }));

		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
		{
			backToMenuSprite.setTextureRect(sf::IntRect({ 0, 80 }, { 80, 40 }));
			SetGameState(MENU);
		}
	}
	else
	{
		backToMenuSprite.setTextureRect(sf::IntRect({ 0, 0 }, { 80, 40 }));
	}
}

void GameOver::PollEvent(sf::RenderWindow& _window)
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

void GameOver::Draw(sf::RenderWindow& _window)
{
	_window.draw(backgroundSprite);
	_window.draw(backgroundVignetteSprite);
	_window.draw(gameOverSprite);
	_window.draw(backToMenuSprite);

	_window.setView(viewCameraMenu);
}

void GameOver::CleanUp()
{

}