#include "Board.hpp"
#include <vector>

void Board::InitBoard()
{
	m_board.insert({ 0, { sf::Vector2f(0.f, 0.f), Market } });
	m_board.insert({ 5, { sf::Vector2f(0.f, 0.f), Buff } });
	m_board.insert({ 7, { sf::Vector2f(0.f, 0.f), Buff } });
	m_board.insert({ 9, { sf::Vector2f(0.f, 0.f), Debuff } });
	m_board.insert({ 10, { sf::Vector2f(0.f, 0.f), Fountain } });
	m_board.insert({ 15, { sf::Vector2f(0.f, 0.f), Buff } });
	m_board.insert({ 20, { sf::Vector2f(0.f, 0.f), Smith } });
	m_board.insert({ 25, { sf::Vector2f(0.f, 0.f), Buff } });
	m_board.insert({ 30, { sf::Vector2f(0.f, 0.f), MiniBoss } });
	m_board.insert({ 35, { sf::Vector2f(0.f, 0.f), Buff } });
	m_board.insert({ 38, { sf::Vector2f(0.f, 0.f), Debuff } });
}

void Board::NewBoardRound()
{
	std::vector<Cell> cells;
	cells.push_back({ sf::Vector2f(0.f, 0.f),Buff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });

	int val;

	val = RandomFromVectorCell(cells);
	CellInsert(1, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(2, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(3, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(4, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(6, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(8, cells, val);

	cells.push_back({ sf::Vector2f(0.f, 0.f),Buff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });

	val = RandomFromVectorCell(cells);
	CellInsert(11, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(12, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(13, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(14, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(16, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(17, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(18, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(19, cells, val);

	cells.push_back({ sf::Vector2f(0.f, 0.f),Buff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Buff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });

	val = RandomFromVectorCell(cells);
	CellInsert(21, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(22, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(23, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(24, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(26, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(27, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(28, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(29, cells, val);

	cells.push_back({ sf::Vector2f(0.f, 0.f),Buff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Buff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });

	val = RandomFromVectorCell(cells);
	CellInsert(31, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(32, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(33, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(34, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(36, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(37, cells, val);
	val = RandomFromVectorCell(cells);
	CellInsert(39, cells, val);
}

int Board::RandomFromVectorCell(const std::vector<Cell>& cells)
{
	int randomIndex = rand() % cells.size();
	return randomIndex;
}
	
void Board::CellInsert(int index, std::vector<Cell>& cell, int val)
{
	m_board.insert({ index, cell[val] });
	cell.erase(cell.begin() + val);
}