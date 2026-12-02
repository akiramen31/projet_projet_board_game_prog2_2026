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


#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1080


enum SlotType
{
    CHESTPLATE_SLOT,
    HELMET_SLOT,
    SINGLE_HANDED_SLOT,
    DUAL_HANDED_SLOT,
    MAGIC_SLOT,
    NONE_SLOT
};

// Define the type of the equipement
enum EquipmentType
{
    CHESTPLATE,
    HELMET,
    WEAPON,
    SHIELD,
    MAGIC,
    BENEDICTION,
    NONE_EQUIPMENT_TYPE
};
enum EquipmentRarity
{
    COMMON,
    UNCOMMON,
    RARE,
    EPIC,
    LEGENDARY
};

#endif 
