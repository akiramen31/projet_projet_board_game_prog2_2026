#include "Game.h"
#include "Board.hpp"
 
Board board(sf::Vector2u(SCREEN_WIDTH, SCREEN_HEIGHT));
sf::View viewBoard(sf::FloatRect({ 0.f, 0.f }, {SCREEN_WIDTH, SCREEN_HEIGHT}));
sf::View viewPlayer(sf::FloatRect({ 0.f, 0.f }, {SCREEN_WIDTH, SCREEN_HEIGHT}));

void Game::Load()
{
	viewBoard.zoom(0.5f);
	viewPlayer.zoom(0.25f);
}

void Game::Update(float _dt)
{
	viewBoard.setCenter(board.GetBoardCenterPosition());
	viewPlayer.setCenter(board.m_board[0].position);
}

void Game::Draw(sf::RenderWindow& _window)
{
	_window.setView(viewPlayer);
	board.draw(_window);
}

void Game::CleanUp()
{

}