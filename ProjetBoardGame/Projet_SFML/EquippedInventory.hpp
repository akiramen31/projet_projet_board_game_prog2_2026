#pragma once

//Entirely made by Kilian
#include "Common.h"
#include "Equipment.hpp"
typedef struct InventoryCase
{

	Equipment* equipment = nullptr;
	bool hasEquipment = false;
	bool isUsed = false;
	int index = 0;

	sf::Vector2f position;
	sf::Texture texture;
	sf::Sprite sprite{ texture };

}InventoryCase;

class InventoryManager
{
public:
	InventoryManager(string _texturePath);
	~InventoryManager();
	InventoryCase caseArray[3][6];
	


	void SetSecondRowUnlocked(bool _value);
	void SetThirdRowUnlocked(bool _value);

	void SetEquipmentToCase(Equipment* _equipment, int _Index);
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
};

