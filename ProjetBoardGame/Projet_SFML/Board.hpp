#pragma once
#include <SFML/Graphics.hpp>
#include <cstdio>
#include <map>

enum CellType
{
	Market,
	Smith,
	Enemy,
	Buff,
	Debuff,
	MiniBoss,
	Fountain
};

struct Cell
{
	sf::Vector2f position;
	CellType type;
};

class Board
{
public:
	Board(sf::Vector2u windowSize);
	//~Board();

	void InitBoard();
	void NewBoardRound();
	void SetBoardPosition(const sf::Vector2f& position);
	void draw(sf::RenderWindow& window, sf::RectangleShape& rect);
	std::map<int, Cell> m_board;

private:
	int RandomFromVectorCell(const std::vector<Cell>& cells);
	void CellInsert(int index, std::vector<Cell>& cell, int val);
	const int cellHeight = 60;
	const int cellWidth = 60;
};

//Board::Board()
//{
//}
//
//Board::~Board()
//{
//}