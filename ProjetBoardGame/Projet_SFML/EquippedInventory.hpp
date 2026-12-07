#pragma once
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



	void SetSecondRowUnlocked(bool _value);
	void SetThirdRowUnlocked(bool _value);

	void SetEquipmentToCase(Equipment* _equipment, int _Index);
	void UnequipEquipment(int _Index);
	void ShowCases();
	void SetPosition(sf::Vector2f _position);
	void InitCasePosition();

	sf::Sprite GetInventorySprite();
	sf::Texture GetInventoryTexture();
	void Draw(sf::RenderWindow& _window);

private:
	bool isSecondRowUnlocked = false;
	bool isThirdRowUnlocked = false;
	sf::Texture texture;
	sf::Sprite sprite;
	sf::Texture caseTexture;
	sf::Sprite caseSprite;
};

