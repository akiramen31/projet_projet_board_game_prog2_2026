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
	//Board();
	//~Board();

	void InitBoard();
	void NewBoardRound();
	std::map<int, Cell> m_board;

private:
	int RandomFromVectorCell(const std::vector<Cell>& cells);
	void CellInsert(int index, std::vector<Cell>& cell, int val);
};

//Board::Board()
//{
//}
//
//Board::~Board()
//{
//}