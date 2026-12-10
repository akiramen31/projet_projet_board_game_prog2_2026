#include "CombatScene.hpp"

CombatScene::CombatScene() : backgroundTexture("Assets/CombatScene/SkyBackground.png"), backgroundSprite(backgroundTexture), backgroundSprite2(backgroundTexture), shadowTexture("Assets/CombatScene/SingleShadow.png"), shadowSprite(shadowTexture), wallTexture("Assets/CombatScene/ChinaWall.png"), wallSprite(wallTexture)
{
	if (!backgroundTexture.loadFromFile("Assets/CombatScene/SkyBackground.png"))
	{
		std::cout << "Error loading background texture" << std::endl;

	}
	if (!shadowTexture.loadFromFile("Assets/CombatScene/SingleShadow.png"))
	{
		std::cout << "Error loading shadow texture" << std::endl;
	}
	backgroundSprite.setTexture(backgroundTexture, true);
	shadowSprite.setTexture(shadowTexture, true);
	wallSprite.setTexture(wallTexture, true);

	unsigned height = backgroundTexture.getSize().y;
	unsigned width = backgroundTexture.getSize().x;

	backgroundSprite.setTexture(backgroundTexture, true);
	backgroundSprite2.setTexture(backgroundTexture, true);

	height = shadowTexture.getSize().y;
	width = shadowTexture.getSize().x;

	shadowSprite.setOrigin(sf::Vector2f(width / 2.f, height / 2.f));
	wallSprite.setOrigin(sf::Vector2f(wallTexture.getSize().x / 2.f, wallTexture.getSize().y / 2.f));
	currentSequence = PLAYER_ROLL;
}

CombatScene::~CombatScene()
{
}


sf::Vector2f CombatScene::ImageToWorld(sf::Vector2f _pixel)
{
	return wallSprite.getTransform().transformPoint(_pixel);
}

void CombatScene::SetShadowsPosition()
{
	enemySpawns.clear();

	enemySpawns.push_back(ImageToWorld({ 317.f, 161.f }));
	enemySpawns.push_back(ImageToWorld({ 345.f, 135.f }));
	enemySpawns.push_back(ImageToWorld({ 365.f, 161.f }));
	enemySpawns.push_back(ImageToWorld({ 394.f, 145.f }));
}

void CombatScene::SendEnemyToCombat(EnemyClass _enemy)
{
	if (enemies.size() < 4)
	{
		enemies.push_back(_enemy);
	}
	else
	{
		std::cout << "Error: Maximum enemies reached. Cannot add more enemies to combat." << std::endl;
	}
}

void CombatScene::setPosition(sf::Vector2f _position)
{
	wallSprite.setPosition(_position);
	skyOrigin = _position - sf::Vector2f(240.f, 135.f);
	playerSpawn = ImageToWorld({ 125.f, 150.f });

	SetShadowsPosition();
}

void CombatScene::Update(sf::RenderWindow& _window, float _dt, Player& _player, Dice& _dice)
{
	float skyWidth = (float)backgroundTexture.getSize().x;
	skyOffset = fmodf(skyOffset + skySpeed * _dt, skyWidth);
	backgroundSprite.setPosition({ skyOrigin.x - skyOffset, skyOrigin.y });
	backgroundSprite2.setPosition({ skyOrigin.x - skyOffset + skyWidth, skyOrigin.y });


	for (unsigned i = 0; i < enemies.size(); i++)
	{
		int width = enemies[i].GetAnimation().GetFrameWidth();


		enemies[i].GetAnimation().GetSprite().setOrigin(sf::Vector2f(enemies[i].GetAnimation().GetFrameWidth() / 2.f, enemies[i].GetAnimation().GetFrameHeight()));
		enemies[i].GetAnimation().GetSprite().setScale(sf::Vector2f(-1.f, 1.f));
		enemies[i].Update(_dt);
	}


	_player.GetAnimation().GetSprite().setScale(sf::Vector2f(1.f, 1.f));
	_player.GetAnimation().GetSprite().setPosition(playerSpawn);

	switch (currentSequence)
	{
	case PLAYER_ROLL:
		_dice.GetAnimation().GetSprite().setPosition({ _player.GetAnimation().GetSprite().getPosition().x, _player.GetAnimation().GetSprite().getPosition().y - 70.f });

		_dice.DisplayDiceValue(_dt, (KEY(KEY_CHOICE::Space)));
		timer += _dt;

		if (_dice.GetValue() > 0 && timer > 3.5f)
		{
			timer = 0.f;
			currentSequence = ENEMY_ROLL;
		}

		break;
	case ENEMY_ROLL:
		for (unsigned i = 0; i < enemies.size(); i++)
		{
			_dice.GetAnimation().GetSprite().setPosition({ enemies[i].GetAnimation().GetSprite().getPosition().x, enemies[i].GetAnimation().GetSprite().getPosition().y - 70.f });

		}
		break;
	case ENEMY_BLOCK:
		break;
	case PLAYER_ACTION:
		break;
	case ENEMY_ACTION:
		break;
	default:
		break;
	}




}

void CombatScene::Draw(sf::RenderWindow& _window, Player& _player, Dice& _dice)
{
	_window.draw(backgroundSprite);
	_window.draw(backgroundSprite2);
	_window.draw(wallSprite);
	for (unsigned i = 0; i < enemies.size(); i++)
	{
		shadowSprite.setPosition(enemySpawns[i]);
		enemies[i].GetAnimation().GetSprite().setPosition(enemySpawns[i]);
		_window.draw(shadowSprite);

		_window.draw(enemies[i].GetAnimation().GetSprite());
	}

	shadowSprite.setPosition(playerSpawn);
	_window.draw(shadowSprite);

	switch (currentSequence)
	{
	case PLAYER_ROLL:
		_window.draw(_dice.GetAnimation().GetSprite());
		break;
	case ENEMY_ROLL:
		for (unsigned i = 0; i < enemies.size(); i++)
		{
			_dice.GetAnimation().GetSprite().setPosition({ enemies[i].GetAnimation().GetSprite().getPosition().x, enemies[i].GetAnimation().GetSprite().getPosition().y - 70.f });
			_dice.DisplayDiceValue(0.016f, 1);
			_window.draw(_dice.GetAnimation().GetSprite());

		}
		break;
	case ENEMY_BLOCK:
		break;
	case PLAYER_ACTION:
		break;
	case ENEMY_ACTION:
		break;
	default:
		break;
	}
}
