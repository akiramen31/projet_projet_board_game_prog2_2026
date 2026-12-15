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

EventCellManager::EventCellManager() : text(font)
{
	if (!font.openFromFile(FONT))
	{
		std::cout << "Impossible de charger " << FONT << std::endl;
		return;
	}

	text.setFont(font);
	text.setCharacterSize(100);
	text.setScale(sf::Vector2f(0.25f, 0.25f));
	text.setPosition(sf::Vector2f(SCREEN_WIDTH * 1.5, SCREEN_HEIGHT * 0.4));
	text.setOutlineColor(sf::Color::Black);
	text.setOutlineThickness(5.f);

	m_buffEvent.insert({ BONUS_COIN,{ 3 } });
	m_buffEvent.insert({ BONUS_COIN_RAND,{ 3 } });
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
	//m_blessingEvent.insert({ BLESSING_ADD_ACTIVATION_ITEM,{ 1 } });
	//m_blessingEvent.insert({ BLESSING_ADD_LINE,{ 1 } });

	m_curseEvent.insert({ CURSE_LOST_POTION,{ 1 } });
	//m_curseEvent.insert({ CURSE_TWO_CELL_DEACTIVATED,{ 1 } });
	//m_curseEvent.insert({ CURSE_EQUIPEMENT_DEACTIVATED,{ 1 } });
	//m_curseEvent.insert({ CURSE_DICE_DEACTIVATED,{ 1 } });
}

void EventCellManager::updateEventCellManager(float _dt)
{
	if (timerText < 0)
	{
		timerText -= _dt;
	}
}

void EventCellManager::DrawEventCellManager(sf::RenderWindow& _window)
{
	//if (timerText > 0)
	{
		_window.draw(text);
	}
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
	val += m_debuffEvent[0].probabilityWeight;

	while (randVal > val)
	{
		index++;
		val += m_buffEvent[index].probabilityWeight;
	}

	//std::cout << "DrawBuffEvent " << index << std::endl;

	switch (index)
	{
	case BONUS_COIN:
		EventCoin(_player, 300, true);
		break;
	case BONUS_COIN_RAND:
		EventCoin(_player, 0, true);
		break;
	case BONUS_BLESSING:
		DrawBlessing(_player, _dice, _inventory);
		break;
	case BONUS_EQUIPEMENT:
		_inventory.SetRandomEquipementFromLootable(_lootableEquipement, _player);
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

bool EventCellManager::DrawDebuffEvent(Player& _player, Dice& _dice, InventoryManager& _inventory)
{
	int totalWeight = 0;

	for (size_t i = 0; i < m_debuffEvent.size(); i++)
	{
		totalWeight += m_debuffEvent.at(i).probabilityWeight;
	}

	int randVal = rand() % totalWeight;
	int val = 0;
	int index = 0;
	val += m_debuffEvent[0].probabilityWeight;

	while (randVal > val)
	{
		index++;
		val += m_debuffEvent[index].probabilityWeight;
	}

	//std::cout << "DrawDebuffEvent " << index << std::endl;

	switch (index)
	{
	case BONUS_LOST_VALUE:
		//cout << "test debuff 1" << endl;
		EventDice(_player, _dice, false);
		break;
	case BONUS_LOST_COIN:
		//cout << "test debuff 2" << endl;
		EventCoin(_player, 0, false);
		break;
	case BONUS_BATTLE:
		//cout << "test debuff 3" << endl;
		return true;
		break;
	case BONUS_CURSE:
		//cout << "test debuff 4" << endl;
		DrawCurse(_player, _dice, _inventory);
		break;
	case BONUS_EMPTY_POTIONS:
		cout << "test debuff 5" << endl;
		EventPotion(_player, false);
		break;
	default:
		break;
	}
	return false;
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
	val += m_debuffEvent[0].probabilityWeight;

	while (randVal > val)
	{
		index++;
		val += m_blessingEvent[index].probabilityWeight;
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
			SetTextEvent("Upgraded a random eqipement");
		}
	}
	break;
	//case BLESSING_ADD_ACTIVATION_ITEM:

	//	break;
	//case BLESSING_ADD_LINE:

	//	break;
	default:
		cout << "default blessing" << endl;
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
	val += m_debuffEvent[0].probabilityWeight;

	while (randVal > val)
	{
		index++;
		val += m_curseEvent[index].probabilityWeight;
	}

	switch (index)
	{
	case CURSE_LOST_POTION:
		cout << "test curse 1" << endl;

		EventPotion(_player, false, true);
		break;
		//case CURSE_TWO_CELL_DEACTIVATED:

		//	break;
		//case CURSE_EQUIPEMENT_DEACTIVATED:

		//	break;
		//case CURSE_DICE_DEACTIVATED:
		//	EventDice(_player, _dice, false);
		//	break;
	default:
		cout << "default curse" << endl;
		break;
	}
}

void EventCellManager::DrawCoinCell(Player& _player)
{
	int coin = _player.GetCoins();

	int val = rand() % 6 + 1;
	coin += val * 50;

	_player.SetCoin(coin);
	SetTextEvent(("You won " + to_string(val * 50) + " coins"));
}

bool EventCellManager::DrawEventCell(Player& _player, Dice& _dice, InventoryManager& _inventory, LootableEquipmentManager& _lootableEquipement, bool isBuff)
{
	if (isBuff)
	{
		DrawBuffEvent(_player, _dice, _inventory, _lootableEquipement);
	}
	else
	{

		//
		// << "test event cell" << endl;
		return DrawDebuffEvent(_player, _dice, _inventory);
	}
	return false;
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
			SetTextEvent(("You won " + to_string(val * 100) + " coins"));
		}
		else
		{
			coin += amount;
			SetTextEvent(("You won " + to_string(amount) + " coins"));
		}
	}
	else
	{
		int val = rand() % 6 + 1;
		coin -= val * 50;
		SetTextEvent(("You lost " + to_string(val * 50) + " coins"));
	}
	_player.SetCoin(coin);
}

void EventCellManager::EventPotion(Player& _player, bool isBuff, bool changePot)
{
	if (changePot)
	{
		if (isBuff)
		{
			_player.AddPotion();
			SetTextEvent("You won a potion");

		}
		else
		{
			_player.LoosePotion();
			SetTextEvent("You lost a potion");
		}
	}
	else
	{
		if (isBuff)
		{
			_player.FillPotion(false);
			SetTextEvent("Your potion are refield");
		}
		else
		{
			_player.EmptyPotion();
			SetTextEvent("Your potion are emptied");
		}
	}
}

void EventCellManager::EventDice(Player& _player, Dice& _dice, bool isBuff)
{
	if (isBuff)
	{
		_player.SetDiceAmount(_player.GetDiceAmount() + 1);
		SetTextEvent("You won a dice");
	}
	else
	{
		int val = _player.GetTurnLeftCursed();
		if (val < 2)
		{
			val = 2;
		}
		_player.SetTurnLeftCursed(val);
		int num = rand() % 6 + 1;
		_dice.SetDeactivatedValue(num);
		SetTextEvent(("You lost the value" + to_string(num) + " for to battle turns"));
	}
}

void EventCellManager::SetTextEvent(string _string)
{
	timerText = 2.f;
	text.setString(_string);
	text.setOrigin(text.getLocalBounds().getCenter());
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
		_player.FillPotion(true);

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