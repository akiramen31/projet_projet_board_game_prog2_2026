#include "Game.h"
#include "Board.hpp"
#include "EventCell.hpp"
#include "Player.hpp"
#include "EquippedInventory.hpp"
#include "Enemy.hpp"

using namespace Game;

Board board;
GameView gameView;
EventCellManager eventCellManager;

AnimationManager animPlayer = AnimationManager("Assets/Player/Player.png", board.m_board[0].position, 4, 3, 32, 59, IDLE, 0.15f, true, true);
Player player(100, 20, animPlayer, "Assets/Background/background_3.png");
InventoryManager inventoryManager("Assets/EquippedInventory/BaseUI.png");


AnimationManager animDice = AnimationManager("Assets/Dice.png", {0, 0}, 6, 1, 20, 20, 0, 0.2f, true, true);
Dice dice(animDice);


void Game::Load()
{
	//====TEST AREA====
	Equipment* RandomEquipment = new Equipment(Equipment::GenerateRandomEquipment());
	Equipment* RandomEquipment2 = new Equipment(Equipment::GenerateRandomEquipment());

	player.SendToInventory(RandomEquipment);
	player.SendToInventory(RandomEquipment2);

	inventoryManager.SetEquipmentToCase(&player.equipmentInventory[0], 0);
	std::cout << "Number of cases: " << RandomEquipment->GetCaseSize() << std::endl;

	inventoryManager.SetEquipmentToCase(&player.equipmentInventory[1], 3);
	std::cout << "Number of cases: " << RandomEquipment2->GetCaseSize() << std::endl;

	inventoryManager.ShowCases();

	/*inventoryManager.UnequipEquipment(0);
	inventoryManager.UnequipEquipment(3);*/

	inventoryManager.SetPosition(sf::Vector2f(SCREEN_WIDTH * 1.5, SCREEN_HEIGHT * 0.5));



	/*std::cout << "Type: " << RandomEquipment->GetType() << std::endl;
	std::cout << "Rarity: " << RandomEquipment->GetRarity() << std::endl;
	std::cout << "Damage: " << RandomEquipment->GetDamage() << std::endl;*/

	//===============

	gameView.viewPlayer = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	//gameView.viewPlayer = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[10].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewUI = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewBoard = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 }), board.GetBoardCenterPosition(), sf::FloatRect({ 0.75f, 0 }, { 0.25f, 0.25f }));
	gameView.viewMarket = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewBattle = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), sf::Vector2f(SCREEN_WIDTH * 1.5, SCREEN_HEIGHT * 1.5), sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewInventory = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), sf::Vector2f(SCREEN_WIDTH * 1.5, SCREEN_HEIGHT * 0.5), sf::FloatRect({ -0.33f, 0.33f }, { 1, 1 }));
	gameView.viewMap = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewSmith = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));

	player.GetAnimation().GetSprite().setPosition(board.m_board[0].position);
	player.GetAnimation().GetSprite().setScale({ -1, 1 });

	dice.GetAnimation().UpdateAnimation(0.000001f);
	dice.GetAnimation().GetSprite().setOrigin({dice.GetAnimation().GetSprite().getGlobalBounds().size.x, dice.GetAnimation().GetSprite().getGlobalBounds().size.y });

	board.NewBoardRound();
}

void Game::Update(sf::RenderWindow& _window, float _dt)
{

	dice.GetAnimation().GetSprite().setPosition({player.GetAnimation().GetSprite().getPosition().x, player.GetAnimation().GetSprite().getPosition().y - 300.f });
	dice.GetAnimation().UpdateAnimation(_dt);

	cout << dice.GetAnimation().GetSprite().getPosition().y << endl;
	cout << player.GetAnimation().GetSprite().getPosition().y << endl;

	if (KEY(KEY_CHOICE::Z))
	{
		dice.GenerateRandomValue(1, 6, dice.GetLastValue());
	}


	cout << dice.GetDiceValue();
	player.MovePlayer(_dt, dice.GetDiceValue(), gameView.viewPlayer, player.GetCaseIndex(), board.m_board);


	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
	{
		SetGameState(MENU);
	}

}

void Game::Draw(sf::RenderWindow& _window)
{
	_window.setView(gameView.viewPlayer);
	board.draw(_window);

	player.Draw(_window);
	dice.Draw(_window);
	

	switch (gameView.inGameState)
	{
	case InBoard:
		_window.setView(gameView.viewBoard);
		board.draw(_window);
		_window.setView(gameView.viewInventory);
		inventoryManager.Draw(_window);
		break;
	case InMarket:
		_window.setView(gameView.viewMarket);
		break;
	case InSmith:
		_window.setView(gameView.viewSmith);
		break;
	case InBattle:
		_window.setView(gameView.viewBattle);
		break;
	case InMap:
		_window.setView(gameView.viewMap);
		break;
	case InInventory:
		_window.setView(gameView.viewInventory);
		break;
	default:
		break;
	}
}

void Game::CleanUp()
{

}

sf::View GameView::CreateView(sf::FloatRect viewSize, sf::Vector2f centerPosition, sf::FloatRect viewPort)
{
	sf::View tempView(viewSize);
	tempView.setCenter(centerPosition);
	tempView.setViewport(viewPort);

	return tempView;
}