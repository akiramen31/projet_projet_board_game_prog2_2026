#pragma once
#include "Common.h"
#include "Equipment.hpp"
#include "Player.hpp"
#include "LootableEquipment.hpp"

#define CELL_WIDTH 30.f
#define CELL_HEIGHT 30.f
#define CELL_HEIGHT_WITH_OFFSET 30
#define HEADER_HEIGHT 30.f

#define MAX_COL 6
#define MAX_ROW 3

#define CELL_WIDTH_INVENTORY 60.f
#define CELL_HEIGHT_INVENTORY 30.f
#define COL_INVENTORY 2
#define ROW_INVENTORY 18

enum Blessing
{

};

enum Curse
{

};

#pragma region Kilian
typedef struct InventoryCase
{
	Equipment* equipment = nullptr;
	bool hasEquipment = false;
	bool isUsed = false;
	int index = 0;
	int size = 1;

	int cursedFor = 0;

	InventoryCase* mainCaseAddress = nullptr;
	sf::Vector2f position;
}InventoryCase;
#pragma endregion

class InventoryManager
{
public:
#pragma region Kilian
	InventoryManager(string _texturePath);
	~InventoryManager();

	// Setters for the second and third rows of the inventory
	void SetSecondRowUnlocked(bool _value) { isSecondRowUnlocked = _value; }
	void SetThirdRowUnlocked(bool _value) { isThirdRowUnlocked = _value; }
	bool GetIsSecondRowUnlocked() { return isSecondRowUnlocked; }
	bool GetIsThirdRowUnlocked() { return isThirdRowUnlocked; }

	void SetPosition(sf::Vector2f _position);

	// Kinda the function to equip an equipment to a case in the inventory, it will check if the case is available and if the equipment can fit in the case
	bool SetEquipmentToCase(Equipment* _equipment, int _Index);

	// visualize the cases in the console for debugging purposes
	void ShowCases();

	//// Getters for the inventory sprite and texture
	//sf::Sprite GetInventorySprite();
	//sf::Texture GetInventoryTexture();

#pragma endregion

#pragma region Akira
	void Update(sf::RenderWindow& _window, float _dt, Player* _player);
	void Draw(sf::RenderWindow& _window);

	void SendToInventory(Equipment* _equipment);
	bool IsEquipementInHand();
	void SetIsEquipementInHand(bool _state);
	Equipment* GetEquipementInHand();
	void SetEquipementInHand(Equipment* _equipment);

	void ChangeStateShownInventory();

	std::vector <Equipment*> EquipmentAtCol(int _col);
	Equipment* GetEquipedEquipementAtIndex(int _index, bool unequip = true);
	int GetRandomEquipedEquipementIndex();

	void SetRandomEquipementFromLootable(LootableEquipmentManager& _lootableEquipement, Player& _player);
#pragma endregion

private:
#pragma region Kilian
	// Initialize the position of the cases based on the inventory sprite's position and scale
	void InitCasePosition();

	void UnequipEquipment(int _Index);

	InventoryCase caseArray[MAX_ROW][MAX_COL];

	// Flags to determine if the second and third rows of the inventory are unlocked
	bool isSecondRowUnlocked = false;
	bool isThirdRowUnlocked = false;

	// Sprite and texture of the inventory background
	sf::Texture textureEquiped;
	sf::Sprite spriteEquiped;
#pragma endregion
#pragma region Akira

	int GetCellIndexAtPosition(sf::Vector2f _position);

	std::string EquipementDataToString(Equipment* _equipement, bool isSizeNeeded = true);

	bool SetEquipmentToInventory(Equipment* _equipment, int _Index);
	int GetInventoryIndexAtPosition(sf::Vector2f _position);
	int GetFirstInventoryFree();

	void SetNewPlayerMaxHP(Player* player);
	void SetNewPlayerDamage(Player* player);
	void SetNewPlayerReductionPoints(Player* player);


	void SetTextureFromRarityEquiped(EquipmentRarity _rarity);
	void SetTextureFromRarityInventory(EquipmentRarity _rarity);

	void SetTextureForEquipement(EquipmentName _name);

	Equipment* equipmentTaken;
	bool isEquipementTaken = false;

	bool isInventoryShown = false;
	bool isKeyPressed = false;
	bool isMousePressed = false;

	sf::Texture textureInventory;
	sf::Sprite spriteInventory;

	sf::Texture textureScroll;
	sf::Sprite spriteScroll;

	sf::Texture textureEquipments;
	sf::Sprite spriteEquipement;

	sf::Texture textureContainer0;
	sf::Texture textureContainer1;
	sf::Texture textureContainer2;
	sf::Texture textureContainer3;
	sf::Texture textureContainer4;
	sf::Sprite spriteContainer;

	sf::Texture textureContainerInventory0;
	sf::Texture textureContainerInventory1;
	sf::Texture textureContainerInventory2;
	sf::Texture textureContainerInventory3;
	sf::Texture textureContainerInventory4;
	sf::Sprite spriteContainerInventory;

	sf::Texture crossedLineTexture;
	sf::Sprite crossedLineSprite;

	sf::SoundBuffer itemEquipBuffer;
	sf::Sound itemEquipSound;



	sf::Font font;

	int scrollHeigthMax = 0;
	int scrollHeigthMin = 0;

	float timerNewItem = 0;
	Equipment* newEquipement;

	map<int, Equipment*> m_Inventory;
#pragma endregion
};
