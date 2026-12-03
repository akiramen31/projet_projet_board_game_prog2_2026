#include "Game.h"
#include "Board.hpp"


Board board(sf::Vector2u(SCREEN_WIDTH, SCREEN_HEIGHT));
sf::View viewBoard(sf::FloatRect({ 0.f, 0.f }, { SCREEN_WIDTH, SCREEN_HEIGHT }));
sf::View viewPlayer(sf::FloatRect({ 0.f, 0.f }, { SCREEN_WIDTH, SCREEN_HEIGHT }));
int val = 0;

void Game::Load()
{
	viewBoard.zoom(2.5f);
	viewPlayer.zoom(2.25f);
	viewBoard.setCenter(board.GetBoardCenterPosition());
	viewPlayer.setCenter(board.m_board[val].position);
	viewBoard.setViewport(sf::FloatRect({ 0.75f, 0 }, { 0.25f, 0.25f }));

}

void Game::Update(float _dt)
{

	//if


	//if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
	//{
	//	val++;
	//	viewPlayer.setCenter(board.m_board[val].position);
	//	if (val >= 40)
	//	{
	//		val = 0;
	//	}
	//}
	//viewBoard.setRotation(viewBoard.getRotation() + sf::degrees(1.f));
}

void Game::Draw(sf::RenderWindow& _window)
{
	_window.setView(viewPlayer);
	board.draw(_window);
	_window.setView(viewBoard);

	board.draw(_window);
}

void Game::CleanUp()
{

}