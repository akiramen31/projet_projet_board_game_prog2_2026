#pragma once
#include "Common.h"
#include <cstdio>

enum CellType
{
	Market,
	Smith,
	Enemy,
	Buff,
	Debuff,
	Gold,
	Blessing,
	MiniBoss,
	Fountain
};

struct Cell
{
	sf::Vector2f position;
	CellType type;
	std::string string;
};

class Board
{
public:
	Board(sf::Vector2u windowSize);
	//~Board();

	void InitBoard();
	void NewBoardRound();
	void SetBoardPosition(const sf::Vector2f& position);
	sf::Vector2f GetBoardCenterPosition();
	void draw(sf::RenderWindow& window);
	std::map<int, Cell> m_board;

private:
	int RandomFromVectorCell(const std::vector<Cell>& cells);
	void CellInsert(int index, std::vector<Cell>& cell, int val);
	void SetTextureToCell();
	const int cellHeight = 36;
	const int cellWidth = 72;
};

//Board::Board()
//{
//}
//
//Board::~Board()
//{
//}