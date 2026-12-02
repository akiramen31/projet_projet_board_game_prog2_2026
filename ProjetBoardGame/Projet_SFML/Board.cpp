#include "Board.hpp"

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
	cells.push_back({ sf::Vector2f(0.f, 0.f),Gold });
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

	cells.push_back({ sf::Vector2f(0.f, 0.f),Gold });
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

	cells.push_back({ sf::Vector2f(0.f, 0.f),Gold });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Gold });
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

	cells.push_back({ sf::Vector2f(0.f, 0.f),Gold });
	cells.push_back({ sf::Vector2f(0.f, 0.f),Gold });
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
	tempPosition.y += cellHeight;
	m_board[20].position = tempPosition;

	tempPosition.x = cellWidth / 2;
	tempPosition.y = cellHeight / 2;

	sf::Vector2f tempPosition2 = { 16.f, 16.f };

	for (size_t i = 1; i <= 10; i++)
	{
		if (i == 1)
		{
			m_board[19].position = { m_board[20].position.x - tempPosition.x - tempPosition2.x, m_board[20].position.y + tempPosition.y + tempPosition2.y };
			m_board[21].position = { m_board[20].position.x + tempPosition.x + tempPosition2.x, m_board[20].position.y + tempPosition.y + tempPosition2.y };
		}
		else if (i == 10)
		{
			m_board[10].position = { m_board[11].position.x - tempPosition.x - tempPosition2.x, m_board[11].position.y + tempPosition.y + tempPosition2.y };
			m_board[30].position = { m_board[29].position.x + tempPosition.x + tempPosition2.x, m_board[29].position.y + tempPosition.y + tempPosition2.y };
		}
		else
		{
			m_board[20 - i].position = { m_board[21 - i].position.x - tempPosition.x, m_board[21 - i].position.y + tempPosition.y };
			m_board[20 + i].position = { m_board[19 + i].position.x + tempPosition.x, m_board[19 + i].position.y + tempPosition.y };
		}
	}

	for (size_t i = 1; i < 10; i++)
	{
		if (i == 1)
		{
			m_board[9].position = { m_board[10].position.x + tempPosition.x + tempPosition2.x, m_board[10].position.y + tempPosition.y + tempPosition2.y };
			m_board[31].position = { m_board[30].position.x - tempPosition.x - tempPosition2.x, m_board[30].position.y + tempPosition.y + tempPosition2.y };
		}
		else
		{
			m_board[10 - i].position = { m_board[11 - i].position.x + tempPosition.x, m_board[11 - i].position.y + tempPosition.y };
			m_board[30 + i].position = { m_board[29 + i].position.x - tempPosition.x, m_board[29 + i].position.y + tempPosition.y };
		}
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
	sf::IntRect rectTexture({ 0, 18 }, { cellWidth, cellHeight });
	textureGoldTile.loadFromFile("Assets/Tiles/Tile_Gold.png", false, rectTexture);
	textureBuffTile.loadFromFile("Assets/Tiles/Tile_Buff.png", false, rectTexture);
	textureDebuffTile.loadFromFile("Assets/Tiles/Tile_Debuff.png", false, rectTexture);
	textureEnemyTile.loadFromFile("Assets/Tiles/Tile_Enemy.png", false, rectTexture);
	textureCornerTile.loadFromFile("Assets/Tiles/Tile_Corner.png", false, rectTexture);

	sf::Sprite spriteTile(textureBuffTile);
	spriteTile.setOrigin({ cellWidth / 2.f, cellHeight / 2.f });


	for (size_t i = 0; i < 40; i++)
	{
		//if (i == 0 || i == 10 || i == 20 || i == 30)
		//{
		//	continue;
		//}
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
		case Blessing:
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

	//spriteTile.setTexture(textureCornerTile);
	//spriteTile.setPosition(m_board[0].position);
	//window.draw(spriteTile);
	//spriteTile.setTexture(textureCornerTile);
	//spriteTile.setPosition(m_board[10].position);
	//window.draw(spriteTile);
	//spriteTile.setTexture(textureCornerTile);
	//spriteTile.setPosition(m_board[20].position);
	//window.draw(spriteTile);
	//spriteTile.setTexture(textureCornerTile);
	//spriteTile.setPosition(m_board[30].position);
	//window.draw(spriteTile);



	//sf::RectangleShape rect(sf::Vector2f(60.f, 60.f));
	//rect.setFillColor(sf::Color::Green);
	//rect.setRotation(sf::degrees(45.f));

	//rect.setPosition(m_board[20].position);
	//window.draw(rect);

	//for (size_t i = 1; i < 20; i++)
	//{
	//	rect.setPosition(m_board[20 + i].position);
	//	window.draw(rect);
	//	rect.setPosition(m_board[20 - i].position);
	//	window.draw(rect);
	//}
	//rect.setPosition(m_board[0].position);
	//window.draw(rect);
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

void Board::SetTextureToCell()
{
	for (size_t i = 0; i < 40; i++)
	{
		switch (m_board[i].type)
		{
		case Market:
			break;
		case Smith:
			break;
		case Enemy:
			break;
		case Buff:
			m_board[i].string = "Asset/Tiles/Buff.png";
			break;
		case Debuff:
			m_board[i].string = "Asset/Tiles/Debuff.png";
			break;
		case Gold:
			break;
		case Blessing:
			break;
		case MiniBoss:
			break;
		case Fountain:
			break;
		default:
			break;
		}
	}
}