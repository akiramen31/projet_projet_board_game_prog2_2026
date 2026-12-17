// Biggest part made by : Alice
//
// Modification by : Loris
//	- modification : MainData
//
// Modification by : xxxx
//	- modification :
// 
//
#pragma once
#ifndef COMMON_H
#define COMMON_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include <iostream>
#include <map>
#include <array>
#include <vector>
#include <list>
#include <time.h>
#include <process.h>
#include <cstdlib>
#include "AssetManager.h"
#include "Animation.h"
#include "GameState.h"
#include "Board.hpp"

#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1080
#define FONT "Assets/PixelOperator.ttf"

enum EquipmentRarity
{
    COMMON_RARITY = 1,
    UNCOMMON_RARITY = 9,
    RARE_RARITY = 12,
    EPIC_RARITY = 15,
    LEGENDARY_RARITY = 18,
    RARITY_COUNT
};

enum EquipmentName
{
    
    SWORD = 0,
    SCIMITAR = 3,
    DAGGER = 6,
    SPEAR = 8,
    AXE = 10,
    MULTISPELL = 13,
    MONOSPELL = 16,
    HELMET = 17,
    CHESTPLATE = 20,
    SHIELD = 23,
    SPIKE_SHIELD = 26
};

enum EquipmentInfo
{
	NUMBER_OF_SPAWN = 0,

	WEAPON_FIRST_TARGET_DAMAGE = 1,
	ARMOR_REDUCTION_DAMAGE = 1,

	WEAPON_SPLIT_DAMAGE = 2,
	ARMOR_COUNTER_DAMAGE = 2,

	WEAPON_REDUCTION_DAMAGE = 3,
	ARMOR_HP_GAIN = 3,

	COST = 4,

	UNCOMMON_PERCENT = 5,
	RARE_PERCENT = 6,
	EPIC_PERCENT = 7,
	LEGENDARY_PERCENT = 8,
};

enum RarirtyPrice
{
    UNCOMMON_VALUE = 260,
    RARE_VALUE = 450,
    EPIC_VALUE = 800,
    LEGENDARY_VALUE = 1400,
};

struct MainData
{
    sf::RenderWindow window = { sf::VideoMode({ SCREEN_WIDTH, SCREEN_HEIGHT }), "The Legend Of Dice", sf::State::Fullscreen };
    sf::Clock clock;
};

struct DroppableEquipment
{
	EquipmentName equipmentName;
	int size;
	EquipmentRarity equipmentRarity;
};
#endif 
