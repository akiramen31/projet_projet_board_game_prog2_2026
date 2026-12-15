// Biggest part made by : Akira
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//
#include "Board.hpp"

Board::Board() : spriteBackground(textureBackground)
{
	spriteBackground.setTexture(textureBackground);

	NewBoardRound();
}

void Board::InitBoard()
{
	m_board.emplace(0, Cell{ sf::Vector2f(0.f, 0.f), MARKET });
	m_board.emplace(5, Cell{ sf::Vector2f(0.f, 0.f), BUFF });
	m_board.emplace(7, Cell{ sf::Vector2f(0.f, 0.f), BUFF });
	m_board.emplace(9, Cell{ sf::Vector2f(0.f, 0.f), DEBUFF });
	m_board.emplace(10, Cell{ sf::Vector2f(0.f, 0.f), FOUNTAIN });
	m_board.emplace(15, Cell{ sf::Vector2f(0.f, 0.f), BUFF });
	m_board.emplace(20, Cell{ sf::Vector2f(0.f, 0.f), SMITH });
	m_board.emplace(25, Cell{ sf::Vector2f(0.f, 0.f), BUFF });
	m_board.emplace(30, Cell{ sf::Vector2f(0.f, 0.f), MINI_BOSS });
	m_board.emplace(35, Cell{ sf::Vector2f(0.f, 0.f), BUFF });
	m_board.emplace(38, Cell{ sf::Vector2f(0.f, 0.f), DEBUFF });
}

void Board::InitRandCell()
{
	std::vector<Cell> cells;
	cells.push_back({ sf::Vector2f(0.f, 0.f),GOLD });
	cells.push_back({ sf::Vector2f(0.f, 0.f),ENEMY });
	cells.push_back({ sf::Vector2f(0.f, 0.f),ENEMY });
	cells.push_back({ sf::Vector2f(0.f, 0.f),DEBUFF });
	cells.push_back({ sf::Vector2f(0.f, 0.f),DEBUFF });
	cells.push_back({ sf::Vector2f(0.f, 0.f),DEBUFF });

	int val;

	for (size_t i = 1; i < 9; i++)
	{
		if (i == 5 || i == 7)
		{
			continue;
		}
		val = RandomFromVectorCell(cells);
		CellInsert(i, cells, val);
	}

	cells.push_back({ sf::Vector2f(0.f, 0.f),GOLD });
	cells.push_back({ sf::Vector2f(0.f, 0.f),ENEMY });
	cells.push_back({ sf::Vector2f(0.f, 0.f),ENEMY });
	cells.push_back({ sf::Vector2f(0.f, 0.f),ENEMY });
	cells.push_back({ sf::Vector2f(0.f, 0.f),ENEMY });
	cells.push_back({ sf::Vector2f(0.f, 0.f),DEBUFF });
	cells.push_back({ sf::Vector2f(0.f, 0.f),DEBUFF });
	cells.push_back({ sf::Vector2f(0.f, 0.f),DEBUFF });

	for (size_t i = 11; i < 20; i++)
	{
		if (i == 15)
		{
			continue;
		}
		val = RandomFromVectorCell(cells);
		CellInsert(i, cells, val);
	}

	cells.push_back({ sf::Vector2f(0.f, 0.f),GOLD });
	cells.push_back({ sf::Vector2f(0.f, 0.f),GOLD });
	cells.push_back({ sf::Vector2f(0.f, 0.f),ENEMY });
	cells.push_back({ sf::Vector2f(0.f, 0.f),ENEMY });
	cells.push_back({ sf::Vector2f(0.f, 0.f),ENEMY });
	cells.push_back({ sf::Vector2f(0.f, 0.f),ENEMY });
	cells.push_back({ sf::Vector2f(0.f, 0.f),DEBUFF });
	cells.push_back({ sf::Vector2f(0.f, 0.f),DEBUFF });

	for (size_t i = 21; i < 30; i++)
	{
		if (i == 25)
		{
			continue;
		}
		val = RandomFromVectorCell(cells);
		CellInsert(i, cells, val);
	}

	cells.push_back({ sf::Vector2f(0.f, 0.f),GOLD });
	cells.push_back({ sf::Vector2f(0.f, 0.f),GOLD });
	cells.push_back({ sf::Vector2f(0.f, 0.f),ENEMY });
	cells.push_back({ sf::Vector2f(0.f, 0.f),ENEMY });
	cells.push_back({ sf::Vector2f(0.f, 0.f),ENEMY });
	cells.push_back({ sf::Vector2f(0.f, 0.f),DEBUFF });
	cells.push_back({ sf::Vector2f(0.f, 0.f),DEBUFF });

	for (size_t i = 31; i < 40; i++)
	{
		if (i == 35 || i == 38)
		{
			continue;
		}
		val = RandomFromVectorCell(cells);
		CellInsert(i, cells, val);
	}
}

void Board::NewBoardRound()
{
	m_board.clear();
	InitBoard();
	InitRandCell();
	SetBoardPosition();
}

void Board::SetBoardPosition()
{
	sf::Vector2f tempPosition = sf::Vector2f(SCREEN_WIDTH / 2, 0);
	tempPosition.y += cellHeight;
	m_board[20].position = tempPosition;

	tempPosition.x = cellWidth / 2.f;
	tempPosition.y = cellHeight / 2.f;

	sf::Vector2f tempPosition2 = { 24.f, 12.f };

	m_board[19].position = { m_board[20].position.x - tempPosition.x - tempPosition2.x, m_board[20].position.y + tempPosition.y + tempPosition2.y };
	m_board[21].position = { m_board[20].position.x + tempPosition.x + tempPosition2.x, m_board[20].position.y + tempPosition.y + tempPosition2.y };

	for (size_t i = 2; i < 10; i++)
	{
		m_board[20 - i].position = { m_board[21 - i].position.x - tempPosition.x, m_board[21 - i].position.y + tempPosition.y };
		m_board[20 + i].position = { m_board[19 + i].position.x + tempPosition.x, m_board[19 + i].position.y + tempPosition.y };
	}

	m_board[10].position = { m_board[11].position.x - tempPosition.x - tempPosition2.x, m_board[11].position.y + tempPosition.y + tempPosition2.y };
	m_board[30].position = { m_board[29].position.x + tempPosition.x + tempPosition2.x, m_board[29].position.y + tempPosition.y + tempPosition2.y };

	m_board[9].position = { m_board[10].position.x + tempPosition.x + tempPosition2.x, m_board[10].position.y + tempPosition.y + tempPosition2.y };
	m_board[31].position = { m_board[30].position.x - tempPosition.x - tempPosition2.x, m_board[30].position.y + tempPosition.y + tempPosition2.y };

	for (size_t i = 2; i < 10; i++)
	{
		m_board[10 - i].position = { m_board[11 - i].position.x + tempPosition.x, m_board[11 - i].position.y + tempPosition.y };
		m_board[30 + i].position = { m_board[29 + i].position.x - tempPosition.x, m_board[29 + i].position.y + tempPosition.y };
	}

	m_board[0].position = { m_board[1].position.x + tempPosition.x + tempPosition2.x, m_board[1].position.y + tempPosition.y + tempPosition2.y };
}

sf::Vector2f Board::GetBoardCenterPosition()
{
	return sf::Vector2f(m_board[20].position.x, m_board[10].position.y);
}

void Board::Update(float _dt)
{
	spriteBackground.move(moveSpeed * _dt);

	sf::Vector2f positionTemp = spriteBackground.getPosition();
	sf::Vector2f size = spriteBackground.getGlobalBounds().size;

	if (positionTemp.x <= 0)
	{
		spriteBackground.move(sf::Vector2f(size.x, 0));
	}
	if (positionTemp.y <= 0)
	{
		spriteBackground.move(sf::Vector2f(0, size.y));
	}
	if (positionTemp.y >= size.y)
	{
		spriteBackground.move(sf::Vector2f(0, -size.y));
	}
}

void Board::Draw(sf::RenderWindow& window)
{
	{
		sf::Vector2f positionTemp = spriteBackground.getPosition();
		sf::Vector2f size = spriteBackground.getGlobalBounds().size;
		sf::Vector2f positionTemp2 = positionTemp - size;
		positionTemp2.y -= size.y;

		for (size_t y = 0; y < 5; y++)
		{
			for (size_t x = 0; x < 3; x++)
			{
				spriteBackground.setPosition(sf::Vector2f((positionTemp2.x + size.x * x), (positionTemp2.y + size.y * y)));
				window.draw(spriteBackground);
			}
		}

		spriteBackground.setPosition(positionTemp);
	}

	sf::IntRect rectTexture({ 0, 18 }, { cellWidth, cellHeight });

	sf::Sprite spriteBG(back);
	spriteBG.setOrigin(sf::Vector2f(988 / 2, 35));
	spriteBG.setPosition(sf::Vector2f(SCREEN_WIDTH / 2, 0));
	window.draw(spriteBG);

	sf::Sprite spriteTile(buff);
	spriteTile.setOrigin({ cellWidth / 2.f, cellHeight / 2.f });

	for (size_t i = 0; i < 40; i++)
	{
		switch (m_board[i].type)
		{
		case MARKET:
			spriteTile.setTexture(corner);
			break;
		case SMITH:
			spriteTile.setTexture(corner);
			break;
		case ENEMY:
			spriteTile.setTexture(enemy);
			break;
		case BUFF:
			spriteTile.setTexture(buff);
			break;
		case DEBUFF:
			spriteTile.setTexture(debuff);
			break;
		case GOLD:
			spriteTile.setTexture(gold);
			break;
		case MINI_BOSS:
			spriteTile.setTexture(corner);
			break;
		case FOUNTAIN:
			spriteTile.setTexture(corner);
			break;
		default:
			break;
		}
		spriteTile.setOrigin({ spriteTile.getGlobalBounds().size.x / 2, spriteTile.getGlobalBounds().size.y / 2 });
		spriteTile.setPosition(m_board[i].position);
		window.draw(spriteTile);
	}

	spriteBG.setTexture(front);
	window.draw(spriteBG);
}

int Board::RandomFromVectorCell(const std::vector<Cell>& cells)
{
	int randomIndex = rand() % cells.size();
	return randomIndex;
}

void Board::CellInsert(int index, std::vector<Cell>& cell, int val)
{
	m_board.emplace(index, cell[val]);
	cell.erase(cell.begin() + val);
}