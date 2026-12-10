// Biggest part made by : Akira
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//

#pragma once
#ifndef BOARD_HPP
#define BOARD_HPP
#include "Common.h"
#include <cstdio>

enum CellType
{
	MARKET,
	SMITH,
	ENEMY,
	BUFF,
	DEBUFF,
	GOLD,
	MINI_BOSS,
	FOUNTAIN
};

struct Cell
{
	sf::Vector2f position;
	CellType type = GOLD;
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

	//if (textureGoldTile.loadFromFile("Assets/Tiles/Tile_Gold.png", false, rectTexture))
	//{
	//}
	//if (textureBuffTile.loadFromFile("Assets/Tiles/Tile_Buff.png", false, rectTexture))
	//{
	//}
	//if (textureDebuffTile.loadFromFile("Assets/Tiles/Tile_Debuff.png", false, rectTexture))
	//{
	//}
	//if (textureEnemyTile.loadFromFile("Assets/Tiles/Tile_Enemy.png", false, rectTexture))
	//{
	//}
	//if (textureCornerTile.loadFromFile("Assets/Tiles/Tile_Corner.png", false, rectTexture))
	//{
	//}
	//if (textureBGFront.loadFromFile("Assets/Background/Board_BG_Front.png", false))
	//{
	//}
	//if (textureBGBack.loadFromFile("Assets/Background/Board_BG_Back.png", false))
	//{
	//}


	sf::Texture gold = sf::Texture("Assets/Tiles/Tile_Gold.png");
	sf::Texture buff = sf::Texture("Assets/Tiles/Tile_Buff.png");
	sf::Texture debuff = sf::Texture("Assets/Tiles/Tile_Debuff.png");
	sf::Texture enemy = sf::Texture("Assets/Tiles/Tile_Enemy.png");
	sf::Texture corner = sf::Texture("Assets/Tiles/Tile_Corner.png");
	sf::Texture front = sf::Texture("Assets/Background/Board_BG_Front.png");
	sf::Texture back = sf::Texture("Assets/Background/Board_BG_Back.png");





};

//Board::~Board()
//{
//}

#endif