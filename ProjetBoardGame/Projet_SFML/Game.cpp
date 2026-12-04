#include "Game.h"
#include "Board.hpp"
#include "EventCell.hpp"
#include "Player.hpp"
#include "EquippedInventory.hpp"
#include "Enemy.hpp"

using namespace Game;


Board board(sf::Vector2u(SCREEN_WIDTH, SCREEN_HEIGHT));
GameView gameView;
EventCellManager eventCellManager;

InventoryManager inventoryManager("Assets/EquippedInventory/BaseUI.png");


	AnimationManager animPlayer = AnimationManager("Assets/Player/Player.png", board.m_board[0].position, 4, 3, 32, 59, IDLE, 0.2f, true, true);
	Player player(100, 20, animPlayer, "Assets/Background/background_3.png");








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
	inventoryManager.SetPosition(sf::Vector2f(SCREEN_WIDTH * 0, SCREEN_HEIGHT * 1));

	/*std::cout << "Type: " << RandomEquipment->GetType() << std::endl;
	std::cout << "Rarity: " << RandomEquipment->GetRarity() << std::endl;
	std::cout << "Damage: " << RandomEquipment->GetDamage() << std::endl;*/

	//===============

	gameView.viewPlayer = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewUI = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewBoard = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 }), board.GetBoardCenterPosition(), sf::FloatRect({ 0.75f, 0 }, { 0.25f, 0.25f }));
	gameView.viewMarket = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewBattle = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewInventory = gameView.CreateView(sf::FloatRect({ SCREEN_WIDTH * 0, SCREEN_HEIGHT * 1 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewMap = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewSmith = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));



	PlayerSpace::player.GetAnimation().GetSprite().setPosition(board.m_board[0].position);
	PlayerSpace::player.GetAnimation().GetSprite().setScale({ -1, 1 });


}

void MovePlayer(float _dt)
{
	int currentCase = PlayerSpace::player.GetCaseIndex();
	int nextCase = PlayerSpace::player.GetCaseIndex() + 1;
	if (nextCase >= 40)
	{
		nextCase = 0;
	}

	PlayerSpace::player.MoveTimerIncremente(_dt);

	float distX = board.m_board[nextCase].position.x - board.m_board[currentCase].position.x;
	float distY = board.m_board[nextCase].position.y - board.m_board[currentCase].position.y;

	float dist = sqrt(distX * distX - distY * distY);

	float angle = atan2f(distY, distX);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))
	{
		if (PlayerSpace::player.GetMoveTimer() > 0.5f)
		{
			PlayerSpace::player.SetIsMoving(true);
		}

		PlayerSpace::player.SetMoveTimer(0.0f);
	}

	if (PlayerSpace::player.GetIsMoving())
	{
		PlayerSpace::player.SetCurrentState(WALK);

		PlayerSpace::player.GetAnimation().GetSprite().move({ (distX / 50), (distY / 50) });

		gameView.viewPlayer.setCenter(PlayerSpace::player.GetAnimation().GetSprite().getPosition());

		if (PlayerSpace::player.GetAnimation().GetSprite().getPosition().x < board.m_board[nextCase].position.x)
		{
			PlayerSpace::player.SetCaseIndex(nextCase);
			PlayerSpace::player.GetAnimation().GetSprite().setPosition(board.m_board[nextCase].position);
			PlayerSpace::player.SetCurrentState(IDLE);
			PlayerSpace::player.SetIsMoving(false);
		}
	}
	else
	{
		gameView.viewPlayer.setCenter(board.m_board[PlayerSpace::player.GetCaseIndex()].position);
	}


	
	player.GetAnimation().GetSprite().setPosition(board.m_board[0].position);
	player.GetAnimation().GetSprite().setScale({ -1, 1 });
	

}



void Game::Update(sf::RenderWindow& _window, float _dt)
{


	
	player.MovePlayer(_dt, 3, board.m_board[player.GetCaseIndex()].position, board.m_board[player.GetCaseIndex() + 1].position);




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