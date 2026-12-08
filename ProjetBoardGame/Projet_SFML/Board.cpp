#include "Board.hpp"

Board::Board()
{
	NewBoardRound();
}

void Board::InitBoard()
{
	m_board.emplace(0, Cell{ sf::Vector2f(0.f, 0.f), Market });
	m_board.emplace(5, Cell{ sf::Vector2f(0.f, 0.f), Buff });
	m_board.emplace(7, Cell{ sf::Vector2f(0.f, 0.f), Buff });
	m_board.emplace(9, Cell{ sf::Vector2f(0.f, 0.f), Debuff });
	m_board.emplace(10, Cell{ sf::Vector2f(0.f, 0.f), Fountain });
	m_board.emplace(15, Cell{ sf::Vector2f(0.f, 0.f), Buff });
	m_board.emplace(20, Cell{ sf::Vector2f(0.f, 0.f), Smith });
	m_board.emplace(25, Cell{ sf::Vector2f(0.f, 0.f), Buff });
	m_board.emplace(30, Cell{ sf::Vector2f(0.f, 0.f), MiniBoss });
	m_board.emplace(35, Cell{ sf::Vector2f(0.f, 0.f), Buff });
	m_board.emplace(38, Cell{ sf::Vector2f(0.f, 0.f), Debuff });
}

void Board::InitRandCell()
{
	std::vector<Cell> cells;
	cells.push_back({ sf::Vector2f(0.f, 0.f),Gold });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });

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

	cells.push_back({ sf::Vector2f(0.f, 0.f),Gold });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });

	for (size_t i = 11; i < 20; i++)
	{
		if (i == 15)
		{
			continue;
		}
		val = RandomFromVectorCell(cells);
		CellInsert(i, cells, val);
	}

	cells.push_back({ sf::Vector2f(0.f, 0.f),Gold });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Gold });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });

	for (size_t i = 21; i < 30; i++)
	{
		if (i == 25)
		{
			continue;
		}
		val = RandomFromVectorCell(cells);
		CellInsert(i, cells, val);
	}

	cells.push_back({ sf::Vector2f(0.f, 0.f),Gold });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Gold });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Enemy });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Debuff });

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

void Board::draw(sf::RenderWindow& window)
{
	sf::Texture textureGoldTile;
	sf::Texture textureBuffTile;
	sf::Texture textureDebuffTile;
	sf::Texture textureEnemyTile;
	sf::Texture textureCornerTile;
	sf::Texture textureBGFront;
	sf::Texture textureBGBack;

	sf::IntRect rectTexture({ 0, 18 }, { cellWidth, cellHeight });
	if (textureGoldTile.loadFromFile("Assets/Tiles/Tile_Gold.png", false, rectTexture))
	{
	}
	if (textureBuffTile.loadFromFile("Assets/Tiles/Tile_Buff.png", false, rectTexture))
	{
	}
	if (textureDebuffTile.loadFromFile("Assets/Tiles/Tile_Debuff.png", false, rectTexture))
	{
	}
	if (textureEnemyTile.loadFromFile("Assets/Tiles/Tile_Enemy.png", false, rectTexture))
	{
	}
	if (textureCornerTile.loadFromFile("Assets/Tiles/Tile_Corner.png", false, rectTexture))
	{
	}
	if (textureBGFront.loadFromFile("Assets/Background/Board_BG_Front.png", false))
	{
	}
	if (textureBGBack.loadFromFile("Assets/Background/Board_BG_Back.png", false))
	{
	}

	sf::Sprite spriteBG(textureBGBack);
	spriteBG.setOrigin(sf::Vector2f(988 / 2, 35));
	spriteBG.setPosition(sf::Vector2f(SCREEN_WIDTH / 2, 0));
	window.draw(spriteBG);


	sf::Sprite spriteTile(textureBuffTile);
	spriteTile.setOrigin({ cellWidth / 2.f, cellHeight / 2.f });


	for (size_t i = 0; i < 40; i++)
	{
		switch (m_board[i].type)
		{
		case Market:
			spriteTile.setTexture(textureCornerTile);
			break;
		case Smith:
			spriteTile.setTexture(textureCornerTile);
			break;
		case Enemy:
			spriteTile.setTexture(textureEnemyTile);
			break;
		case Buff:
			spriteTile.setTexture(textureBuffTile);
			break;
		case Debuff:
			spriteTile.setTexture(textureDebuffTile);
			break;
		case Gold:
			spriteTile.setTexture(textureGoldTile);
			break;
		case MiniBoss:
			spriteTile.setTexture(textureCornerTile);
			break;
		case Fountain:
			spriteTile.setTexture(textureCornerTile);
			break;
		default:
			break;
		}
		spriteTile.setPosition(m_board[i].position);
		window.draw(spriteTile);
	}

	spriteBG.setTexture(textureBGFront);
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