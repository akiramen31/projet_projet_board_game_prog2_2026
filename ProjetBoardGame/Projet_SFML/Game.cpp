#include "Game.h"
#include "Board.hpp"
#include "Player.hpp"
#include "EquippedInventory.hpp"
#include "Enemy.hpp"

using namespace Game;


Board board(sf::Vector2u(SCREEN_WIDTH, SCREEN_HEIGHT));
GameView gameView;

namespace PlayerSpace
{
	AnimationManager animPlayer = AnimationManager("Assets/Player/Player.png", board.m_board[0].position, 4, 3, 32, 59, IDLE, 0.2f, true, true);
	Player player = Player(100, 20, animPlayer, "Assets/Background/background_3.png");

}





void Game::Load()
{
	//====TEST AREA====

	
	//Player* player = new Player(100, 10, an "Assets/Enemy/Pawn.png");
	Equipment* RandomEquipment = new Equipment(Equipment::GenerateRandomEquipment());
	Equipment* RandomEquipment2 = new Equipment(Equipment::GenerateRandomEquipment());



	InventoryManager* inventoryManager = new InventoryManager();


	inventoryManager->SetEquipmentToCase(RandomEquipment, 0);
	inventoryManager->SetEquipmentToCase(RandomEquipment2, 3);
	inventoryManager->ShowCases();


	/*std::cout << "Type: " << RandomEquipment->GetType() << std::endl;
	std::cout << "Rarity: " << RandomEquipment->GetRarity() << std::endl;
	std::cout << "Damage: " << RandomEquipment->GetDamage() << std::endl;*/
	std::cout << "Number of cases: " << RandomEquipment->GetCaseSize() << std::endl;
	std::cout << "Number of cases: " << RandomEquipment2->GetCaseSize() << std::endl;
	//===============

	gameView.viewPlayer = gameView.CreateView(0.25f, board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewUI = gameView.CreateView(0.25f, board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewBoard = gameView.CreateView(0.5f, board.GetBoardCenterPosition(), sf::FloatRect({ 0.75f, 0 }, { 0.25f, 0.25f }));
	gameView.viewMarket = gameView.CreateView(0.25f, board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewBatle = gameView.CreateView(0.25f, board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewInventory = gameView.CreateView(0.25f, board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewMap = gameView.CreateView(0.25f, board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewSmith = gameView.CreateView(0.25f, board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));

	
	PlayerSpace::player.GetAnimation().GetSprite().setPosition(board.m_board[0].position);
	PlayerSpace::player.GetAnimation().GetSprite().setScale({ -1, 1 });
	

}

void MovePlayer(float _dt)
{
	int currentCase = PlayerSpace::player.GetCaseIndex();
	int nextCase = PlayerSpace::player.GetCaseIndex() + 1;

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

		PlayerSpace::player.GetAnimation().GetSprite().move({ (distX / 100), (distY / 100) });

		if (PlayerSpace::player.GetAnimation().GetSprite().getPosition().x < board.m_board[nextCase].position.x)
		{
			PlayerSpace::player.SetCaseIndex(nextCase);
			PlayerSpace::player.GetAnimation().GetSprite().setPosition(board.m_board[nextCase].position);
			PlayerSpace::player.SetCurrentState(IDLE);
			PlayerSpace::player.SetIsMoving(false);
		}

	}

	PlayerSpace::player.Update(_dt, board.m_board[PlayerSpace::player.GetCaseIndex()].position);
}

void Game::Update(sf::RenderWindow& _window, float _dt)
{

	
	MovePlayer(_dt);



	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);


}

void Game::Draw(sf::RenderWindow& _window)
{
	_window.setView(gameView.viewPlayer);
	board.draw(_window);

	PlayerSpace::player.Draw(_window);
	
	switch (gameView.inGameState)
	{
	case InBoard:
		_window.setView(gameView.viewBoard);
		break;
	case InMarket:
		_window.setView(gameView.viewMarket);
		break;
	case InSmith:
		_window.setView(gameView.viewSmith);
		break;
	case InBatle:
		_window.setView(gameView.viewBatle);
		break;
	case InMap:
		_window.setView(gameView.viewMap);
		break;
	case InInvetory:
		_window.setView(gameView.viewInventory);
		break;
	default:
		break;
	}
	board.draw(_window);


}

void Game::CleanUp()
{

}

sf::View GameView::CreateView(float zoom, sf::Vector2f centerPosition, sf::FloatRect viewPort)
{
	sf::View tempView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH, SCREEN_HEIGHT }));
	tempView.zoom(zoom);
	tempView.setCenter(centerPosition);
	tempView.setViewport(viewPort);

	return tempView;
}