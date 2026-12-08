// Biggest part made by : Kilian
//
// Modification by :
//	- modification :
//
// Modification by :
//	- modification :
// 
//

#pragma once // IR ALICE ADD DEFINE IFNDEF
//Entirely made by Kilian
#include "Common.h"
#include "Equipment.hpp"

#define CASE_WIDTH 53.f
#define CASE_HEIGHT 46.f
#define CASE_HEIGHT_WITH_OFFSET 39
#define HEADER_HEIGHT 42.f

#define MAX_COL 6
#define MAX_ROW 3
typedef struct InventoryCase
{

	Equipment* equipment = nullptr;
	bool hasEquipment = false;
	bool isUsed = false;
	int index = 0;
	int size = 1;

	InventoryCase* mainCaseAddress = nullptr;
	sf::Vector2f position;
}InventoryCase;


class InventoryManager
{
public:
	InventoryManager(string _texturePath);
	~InventoryManager();
	InventoryCase caseArray[MAX_ROW][MAX_COL];


	// Setters for the second and third rows of the inventory
	void SetSecondRowUnlocked(bool _value);
	void SetThirdRowUnlocked(bool _value);


	void SetPosition(sf::Vector2f _position);

	// Kinda the function to equip an equipment to a case in the inventory, it will check if the case is available and if the equipment can fit in the case
	void SetEquipmentToCase(Equipment* _equipment, int _Index);
	
	void UnequipEquipment(int _Index);

	// visualize the cases in the console for debugging purposes
	void ShowCases();

	// Initialize the position of the cases based on the inventory sprite's position and scale
	void InitCasePosition();

	// Getters for the inventory sprite and texture
	sf::Sprite GetInventorySprite();
	sf::Texture GetInventoryTexture();

	void Draw(sf::RenderWindow& _window);

private:
	// Flags to determine if the second and third rows of the inventory are unlocked
	bool isSecondRowUnlocked = false;
	bool isThirdRowUnlocked = false;

	// Sprite and texture of the inventory background
	sf::Texture texture;
	sf::Sprite sprite;

	// Sprite and texture of the case that has equipment in it, used to draw the background of the equipped equipment cases
	sf::Texture caseTexture;
	sf::Sprite caseSprite;
};