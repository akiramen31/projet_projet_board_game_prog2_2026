#include "Game.h"
#include "Board.hpp"
#include "Player.hpp"
#include "Enemy.hpp"

using namespace Game;


Board board(sf::Vector2u(SCREEN_WIDTH, SCREEN_HEIGHT));
GameView gameView;

AnimationManager animPlayer = AnimationManager("Assets/Player/Pawn.png", { 0, SCREEN_HEIGHT / 2 }, 8, 4, 0, 1.f, true, true);
Player player = Player(100, 20, animPlayer, "Assets/Background/background_1.png");

AnimationManager AnimPawn = AnimationManager("Assets/Enemy/Pawn.png", { SCREEN_WIDTH / 2,(SCREEN_HEIGHT / 2) - 200 }, 8, 4, 0, 2.f, true, true);


void Game::Load()
{
	gameView.viewPlayer = gameView.CreateView(0.25f, board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewUI = gameView.CreateView(0.25f, board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewBoard = gameView.CreateView(0.5f, board.GetBoardCenterPosition(), sf::FloatRect({ 0.75f, 0 }, { 0.25f, 0.25f }));
	gameView.viewMarket = gameView.CreateView(0.25f, board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewBatle = gameView.CreateView(0.25f, board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewInventory = gameView.CreateView(0.25f, board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewMap = gameView.CreateView(0.25f, board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewSmith = gameView.CreateView(0.25f, board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));

	

}

void Game::Update(sf::RenderWindow& _window, float _dt)
{

	player.Update(_dt, board.m_board[0].position);


	sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);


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