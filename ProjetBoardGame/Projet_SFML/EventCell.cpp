// Biggest part made by : Akira
//
// Modification by : xxxx
//	- modification : 
//
// Modification by : xxxx
//	- modification :
// 
//

#include "EventCell.hpp"

EventCellManager::EventCellManager()
{
	m_buffEvent.insert({ BONUS_COIN,{ 3 } });
	m_buffEvent.insert({ BONUS_COIN_COIN,{ 3 } });
	m_buffEvent.insert({ BONUS_BLESSING,{ 1 } });
	m_buffEvent.insert({ BONUS_EQUIPEMENT,{ 1 } });
	m_buffEvent.insert({ BONUS_REFILL_POTIONS,{ 1 } });
	m_buffEvent.insert({ BONUS_ADD_POTION,{ 1 } });

	m_debuffEvent.insert({ BONUS_LOST_VALUE,{ 1 } });
	m_debuffEvent.insert({ BONUS_LOST_COIN,{ 3 } });
	m_debuffEvent.insert({ BONUS_BATTLE,{ 2 } });
	m_debuffEvent.insert({ BONUS_CURSE,{ 1 } });
	m_debuffEvent.insert({ BONUS_EMPTY_POTIONS,{ 1 } });

	m_blessingEvent.insert({ BLESSING_COIN,{ 2 } });
	m_blessingEvent.insert({ BLESSING_ADD_DICE,{ 1 } });
	m_blessingEvent.insert({ BLESSING_UPGRADE_ITEM,{ 1 } });
	m_blessingEvent.insert({ BLESSING_ADD_ACTIVATION_ITEM,{ 1 } });
	m_blessingEvent.insert({ BLESSING_ADD_LINE,{ 1 } });

	m_curseEvent.insert({ CURSE_LOST_POTION,{ 1 } });
	m_curseEvent.insert({ CURSE_TWO_CELL_DEACTIVATED,{ 1 } });
	m_curseEvent.insert({ CURSE_EQUIPEMENT_DEACTIVATED,{ 1 } });
	m_curseEvent.insert({ CURSE_DICE_DEACTIVATED,{ 1 } });
}

void EventCellManager::DrawBuffEvent(Player& _player, Dice& _dice, InventoryManager& _inventory, LootableEquipmentManager& _lootableEquipement)
{
	int totalWeight = 0;

	for (size_t i = 0; i < m_buffEvent.size(); i++)
	{
		totalWeight += m_buffEvent.at(i).probabilityWeight;
	}

	int randVal = rand() % totalWeight;
	int val = 0;
	int index = 0;

	while (randVal > val)
	{
		val += m_buffEvent[index].probabilityWeight;
		index++;
	}

	//std::cout << "DrawBuffEvent " << index << std::endl;

	switch (index)
	{
	case BONUS_COIN:
		EventCoin(_player, 300, true);
		break;
	case BONUS_COIN_COIN:
		EventCoin(_player, 0, true);
		break;
	case BONUS_BLESSING:
		DrawBlessing(_player, _dice, _inventory);
		break;
	case BONUS_EQUIPEMENT:
	{
		Equipment* RandomEquipment = new Equipment(_lootableEquipement.LootableEquipmentManager::LootRandomEquipment());
		Equipment* RandomEquipment2 = new Equipment(_lootableEquipement.LootableEquipmentManager::LootRandomEquipment());
		_inventory.SendToInventory(RandomEquipment);
	}
	break;
	case BONUS_REFILL_POTIONS:
		EventPotion(_player);
		break;
	case BONUS_ADD_POTION:
		EventPotion(_player, true, true);
		break;
	default:
		break;
	}
}

void EventCellManager::DrawDebuffEvent(Player& _player, Dice& _dice, InventoryManager& _inventory)
{
	int totalWeight = 0;

	for (size_t i = 0; i < m_debuffEvent.size(); i++)
	{
		totalWeight += m_debuffEvent.at(i).probabilityWeight;
	}

	int randVal = rand() % totalWeight;
	int val = 0;
	int index = 0;

	while (randVal > val)
	{
		
		val += m_debuffEvent[index].probabilityWeight;
		index++;
	}

	//std::cout << "DrawDebuffEvent " << index << std::endl;

	switch (index)
	{
	case BONUS_LOST_VALUE:
		cout << "test debuff 1" << endl;
		break;
	case BONUS_LOST_COIN:
		cout << "test debuff 2" << endl;
		EventCoin(_player, 0, false);
		break;
	case BONUS_BATTLE:
		cout << "test debuff 3" << endl;
		break;
	case BONUS_CURSE:
		cout << "test debuffk 4" << endl;
		DrawCurse(_player, _dice, _inventory);
		break;
	case BONUS_EMPTY_POTIONS:
		cout << "test debuff 5" << endl;
		EventPotion(_player, false);
		break;
	default:
		break;
	}
}

void EventCellManager::DrawBlessing(Player& _player, Dice& _dice, InventoryManager& _inventory)
{
	int totalWeight = 0;

	for (size_t i = 0; i < m_blessingEvent.size(); i++)
	{
		totalWeight += m_blessingEvent.at(i).probabilityWeight;
	}

	int randVal = rand() % totalWeight;
	int val = 0;
	int index = 0;

	while (randVal > val)
	{
		val += m_blessingEvent[index].probabilityWeight;
		index++;
	}

	switch (index)
	{
	case BLESSING_COIN:
		EventCoin(_player, 2500);
		break;
	case BLESSING_ADD_DICE:
		EventDice(_player, _dice, true);
		break;
	case BLESSING_UPGRADE_ITEM:
	{
		int index = _inventory.GetRandomEquipedEquipementIndex();

		if (index > 0)
		{
			Equipment* tempEquipment = _inventory.GetEquipedEquipementAtIndex(index);
			tempEquipment->GetRarityValues(LEGENDARY_RARITY);
			_inventory.SetEquipmentToCase(tempEquipment, index);
		}
	
	}
	break;
	case BLESSING_ADD_ACTIVATION_ITEM:

		break;
	case BLESSING_ADD_LINE:

		break;
	default:
		break;
	}
}

void EventCellManager::DrawCurse(Player& _player, Dice& _dice, InventoryManager& _inventory)
{
	int totalWeight = 0;

	for (size_t i = 0; i < m_curseEvent.size(); i++)
	{
		totalWeight += m_curseEvent.at(i).probabilityWeight;
	}

	int randVal = rand() % totalWeight;
	int val = 0;
	int index = 0;

	while (randVal > val)
	{
		val += m_curseEvent[index].probabilityWeight;
		index++;
	}

	switch (index)
	{
	case CURSE_LOST_POTION:
		EventPotion(_player, false, true);
		break;
	case CURSE_TWO_CELL_DEACTIVATED:

		break;
	case CURSE_EQUIPEMENT_DEACTIVATED:

		break;
	case CURSE_DICE_DEACTIVATED:
		EventDice(_player, _dice, false);
		break;
	default:
		break;
	}
}

void EventCellManager::DrawCoinCell(Player& _player)
{
	int coin = _player.GetCoins();

	int val = rand() % 6 + 1;
	coin += val * 50;

	_player.SetCoin(coin);
}

void EventCellManager::DrawEventCell(Player& _player, Dice& _dice, InventoryManager& _inventory, LootableEquipmentManager& _lootableEquipement, bool isBuff)
{
	if (isBuff)
	{
		DrawBuffEvent(_player, _dice, _inventory, _lootableEquipement);
	}
	else
	{

		//
		// << "test event cell" << endl;
		DrawDebuffEvent(_player, _dice, _inventory);
	}
}

void EventCellManager::EventCoin(Player& _player, int amount, bool isBuff)
{
	int coin = _player.GetCoins();

	if (isBuff)
	{
		if (amount == 0)
		{
			int val = rand() % 6 + 1;
			coin += val * 100;
		}
		else
		{
			coin += amount;
		}
	}
	else
	{
		int val = rand() % 6 + 1;
		coin -= val * 50;
	}
	_player.SetCoin(coin);
}

void EventCellManager::EventPotion(Player& _player, bool isBuff, bool changePot)
{
	if (changePot)
	{
		if (isBuff)
		{
			Potion healthPotion;
			_player.potionInventory.push_back(healthPotion);
		}
		else
		{
			cout << "erase test" << endl;
			cout << _player.potionInventory.size() << endl;

			if (_player.potionInventory.size() > 0)
			{
				_player.potionInventory.pop_back();
			}
		}
	}
	else
	{
		if (isBuff)
		{
			for (unsigned int i = 0; i < _player.potionInventory.size(); i++)
			{
				if (_player.potionInventory[i].isEmpty)
				{
					_player.potionInventory[i].isEmpty = false;
					return;
				}
			}
		}
		else
		{
			cout << "is not empty" << endl;
			for (unsigned int i = 0; i < _player.potionInventory.size(); i++)
			{
				if (!_player.potionInventory[i].isEmpty)
				{
					_player.potionInventory[i].isEmpty = true;
					return;
				}
			}
		}
	}
}

void EventCellManager::EventDice(Player& _player, Dice& _dice, bool isBuff)
{
	if (isBuff)
	{
		//_player.equipmentInventory.push_back();
	}
	else
	{
		int val = _player.GetTurnLeftCursed();
		if (val < 2)
		{
			val = 2;
		}
		_player.SetTurnLeftCursed(val);
		_dice.SetDeactivatedValue(rand() % 6 + 1);
	}
}


void EventCellManager::CheckCornerCase(CornerEvent _event, Player& _player)
{
	switch (_event)
	{
	case FOUNTAIN_CELL:
		FountainCase(_player);
		break;

	case FORGE_CELL:
		ForgeCase(_player);
		break;

	case MARKET_CELL:
		MarketCase(_player);
		break;

	case START_CELL:
		StartCase(_player);
		break;

	default:
		break;
	}


}

#pragma region CornerCase

void EventCellManager::FountainCase(Player& _player)
{
	if (!travelFountain)
	{
		for (unsigned int i = 0; i < _player.potionInventory.size(); i++)
		{
			if (_player.potionInventory[i].isEmpty)
			{
				_player.potionInventory[i].isEmpty = false;
			}
		}

		travelFountain = true;
	}
}

void EventCellManager::StartCase(Player& _player)
{
	travelForge = false;
	travelFountain = false;
	travelMarket = false;
	_player.IncrementeSemiTurnCount();
}

void EventCellManager::MarketCase(Player& _player)
{
	if (!travelMarket)
	{

		travelMarket = true;
	}
}

void EventCellManager::ForgeCase(Player& _player)
{
	if (!travelForge)
	{
		_player.IncrementeSemiTurnCount();

	}
}

#pragma endregion