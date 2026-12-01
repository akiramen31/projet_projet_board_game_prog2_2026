#include "Board.hpp"
#include <vector>

Board::Board(sf::Vector2u windowSize)
{
	InitBoard();
	NewBoardRound();
	SetBoardPosition({ windowSize.x / 2.f, 0.f });

	//for (size_t i = 0; i < m_board.size(); i++)
	//{
	//	std::cout << "Cell " << i << ": Type = ";
	//	switch (m_board[i].type)
	//	{
	//	case Market:
	//		std::cout << "Market";
	//		break;
	//	case Smith:
	//		std::cout << "Smith";
	//		break;
	//	case Enemy:
	//		std::cout << "Enemy";
	//		break;
	//	case Buff:
	//		std::cout << "Buff";
	//		break;
	//	case Debuff:
	//		std::cout << "Debuff";
	//		break;
	//	case MiniBoss:
	//		std::cout << "MiniBoss";
	//		break;
	//	case Fountain:
	//		std::cout << "Fountain";
	//		break;
	//	default:
	//		break;
	//	}
	//	std::cout << ", Position = (" << m_board[i].position.x << ", " << m_board[i].position.y << ")";
	//	std::cout << std::endl;
	//}
}

void Board::InitBoard()
{
	m_board.insert({ 0,{ sf::Vector2f(0.f, 0.f), Market } });
	m_board.insert({ 5,{ sf::Vector2f(0.f, 0.f), Buff } });
	m_board.insert({ 7,{ sf::Vector2f(0.f, 0.f), Buff } });
	m_board.insert({ 9,{ sf::Vector2f(0.f, 0.f), Debuff } });
	m_board.insert({ 10,{ sf::Vector2f(0.f, 0.f), Fountain } });
	m_board.insert({ 15,{ sf::Vector2f(0.f, 0.f), Buff } });
	m_board.insert({ 20,{ sf::Vector2f(0.f, 0.f), Smith } });
	m_board.insert({ 25,{ sf::Vector2f(0.f, 0.f), Buff } });
	m_board.insert({ 30,{ sf::Vector2f(0.f, 0.f), MiniBoss } });
	m_board.insert({ 35,{ sf::Vector2f(0.f, 0.f), Buff } });
	m_board.insert({ 38,{ sf::Vector2f(0.f, 0.f), Debuff } });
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

void Board::SetBoardPosition(const sf::Vector2f& position)
{
	sf::Vector2f tempPosition = position;
	tempPosition.y += sqrt(2) * cellHeight / 2;
	m_board[20].position = tempPosition;

	tempPosition.x = sqrt(3) * cellWidth / 2;
	tempPosition.y = sqrt(2) * cellHeight / 2;

	for (size_t i = 1; i <= 10; i++)
	{
		m_board[20 - i].position = { m_board[21 - i].position.x - tempPosition.x, m_board[21 - i].position.y + tempPosition.y };
		m_board[20 + i].position = { m_board[19 + i].position.x + tempPosition.x, m_board[19 + i].position.y + tempPosition.y };
	}

	for (size_t i = 1; i < 10; i++)
	{
		m_board[10 - i].position = { m_board[11 - i].position.x + tempPosition.x, m_board[11 - i].position.y + tempPosition.y };
		m_board[30 + i].position = { m_board[29 + i].position.x - tempPosition.x, m_board[29 + i].position.y + tempPosition.y };
	}

	m_board[0].position = { m_board[1].position.x + tempPosition.x, m_board[1].position.y + tempPosition.y };
}

void Board::draw(sf::RenderWindow& window, sf::RectangleShape& rect)
{
	rect.setPosition(m_board[20].position);
	window.draw(rect);

	for (size_t i = 1; i < 20; i++)
	{
		rect.setPosition(m_board[20 + i].position);
		window.draw(rect);
		rect.setPosition(m_board[20 - i].position);
		window.draw(rect);
	}
	rect.setPosition(m_board[0].position);
	window.draw(rect);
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