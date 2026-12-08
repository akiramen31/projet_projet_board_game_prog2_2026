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
	Board();
	//~Board();



	void InitBoard();
	void InitRandCell();
	void NewBoardRound();
	void SetBoardPosition();
	sf::Vector2f GetBoardCenterPosition();
	void draw(sf::RenderWindow& window);
	std::map<int, Cell> m_board;

private:
	int RandomFromVectorCell(const std::vector<Cell>& cells);
	void CellInsert(int index, std::vector<Cell>& cell, int val);
	const int cellWidth = 72;
	const int cellHeight = 36;
};

//Board::~Board()
//{
//}