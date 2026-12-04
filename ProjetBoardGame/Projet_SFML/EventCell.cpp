#include "EventCell.hpp"

EventManager::EventManager()
{
	m_buffEvent.insert({ BonusCoin,{ 3 } });
	m_buffEvent.insert({ BonusCoinDice,{ 3 } });
	m_buffEvent.insert({ BonusBlessing,{ 1 } });
	m_buffEvent.insert({ BonusEquipement,{ 1 } });
	m_buffEvent.insert({ BonusRefillPotions,{ 1 } });
	m_buffEvent.insert({ BonusAddPotion,{ 1 } });

	m_debuffEvent.insert({ BonusLostValue,{ 1 } });
	m_debuffEvent.insert({ BonusLostCoin,{ 3 } });
	m_debuffEvent.insert({ BonusBatle,{ 2 } });
	m_debuffEvent.insert({ BonusCurse,{ 1 } });
	m_debuffEvent.insert({ BonusEmptyPotions,{ 1 } });
	m_debuffEvent.insert({ BonusEquipementLock,{ 1 } });
	m_debuffEvent.insert({ BonusCellLock,{ 1 } });

	m_blessingEvent.insert({ BlessingCoin,{ 2 } });
	m_blessingEvent.insert({ BlessingAddDice,{ 1 } });
	m_blessingEvent.insert({ BlessingUpgradeItem,{ 1 } });
	m_blessingEvent.insert({ BlessingAddActivationItem,{ 1 } });
	m_blessingEvent.insert({ BlessingAddLine,{ 1 } });

	m_curseEvent.insert({ CurseLostPotion,{ 1 } });
	m_curseEvent.insert({ CurseTwoCellDeactivate,{ 1 } });
	m_curseEvent.insert({ CurseItemDeactivate,{ 1 } });
	m_curseEvent.insert({ CurseDiceDeactivate,{ 1 } });
}

void EventManager::DrawBuffEvent(Player& _player)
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
	case BonusCoin:
		EventCoin(_player, 300, true);
		break;
	case BonusCoinDice:
		EventCoin(_player, 0, true);
		break;
	case BonusBlessing:
		DrawBlessing(_player);
		break;
	case BonusEquipement:

		break;
	case BonusRefillPotions:
		EventPotion(_player);
		break;
	case BonusAddPotion:
		EventPotion(_player, true, true);
		break;
	default:
		break;
	}
}

void EventManager::DrawDebuffEvent(Player& _player)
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
	case BonusLostValue:

		break;
	case BonusLostCoin:
		EventCoin(_player, 0, false);
		break;
	case BonusBatle:

		break;
	case BonusCurse:
		DrawCurse(_player);
		break;
	case BonusEmptyPotions:
		EventPotion(_player, false);
		break;
	case BonusEquipementLock:

		break;
	case BonusCellLock:

		break;
	default:
		break;
	}
}

void EventManager::DrawBlessing(Player& _player)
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
	case BlessingCoin:
		EventCoin(_player, 2500);
		break;
	case BlessingAddDice:

		break;
	case BlessingUpgradeItem:

		break;
	case BlessingAddActivationItem:

		break;
	case BlessingAddLine:

		break;
	default:
		break;
	}
}

void EventManager::DrawCurse(Player& _player)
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
	case CurseLostPotion:
		EventPotion(_player, false, true);
		break;
	case CurseTwoCellDeactivate:

		break;
	case CurseItemDeactivate:

		break;
	case CurseDiceDeactivate:

		break;
	default:
		break;
	}
}

void EventManager::DrawCoinCell(Player& _player)
{
	int coin = _player.GetCoins();

	int val = rand() % 6 + 1;
	coin += val * 50;

	_player.SetCoin(coin);
}

void EventManager::EventCoin(Player& _player, int amount, bool isBuff)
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

void EventManager::EventPotion(Player& _player, bool isBuff, bool changePot)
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
			_player.potionInventory.erase(_player.potionInventory.end() + _player.potionInventory.size() - 1);
		}
	}
	else
	{
		if (isBuff)
		{
			for (int i = 0; i < _player.potionInventory.size(); i++)
			{
				if (_player.potionInventory[i].isEmpty)
				{
					_player.potionInventory[i].isEmpty = true;
					return;
				}
			}
		}
		else
		{
			for (int i = 0; i < _player.potionInventory.size(); i++)
			{
				if (!_player.potionInventory[i].isEmpty)
				{
					_player.potionInventory[i].isEmpty = false;
				}
			}
		}
	}
}
