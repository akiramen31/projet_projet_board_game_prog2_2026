#ifndef COMMON_H
#define COMMON_H

#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <map>
#include <array>
#include <vector>
#include "AssetManager.h"
#include "Animation.h"
#include <list>
#include <time.h>
#include <process.h>

#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1080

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

#endif 
