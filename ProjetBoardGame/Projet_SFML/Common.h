#ifndef COMMON_H
#define COMMON_H

#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <map>
#include <array>
#include <vector>
#include <list>
#include <time.h>
#include <process.h>
#include "AssetManager.h"
#include "Animation.h"
#include "GameState.h"
#include "Board.hpp"

#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1080
#define FONT "Assets/PixelOperator.ttf"

enum EquipmentRarity
{
    COMMON,
    UNCOMMON,
    RARE,
    EPIC,
    LEGENDARY,
    RARITY_COUNT
};

enum EquipmentType
{
    SWORD,
    SCIMITIAR,
    DAGGER,
    SPEAR,
    AXE,
    MULTISPELL,
    MONOSPELL,
    HELMET,
    CHESTPLATE,
    SHIELD,
    SPIKE_SHIELD,
    EQUIPMENT_COUNT
};

struct MainData
{
    sf::RenderWindow window = { sf::VideoMode({ SCREEN_WIDTH, SCREEN_HEIGHT }), "Board Game" };
    sf::Clock clock;
};
#endif 
