#include "Game.h"
#include "Board.hpp"
#include "EventCell.hpp"
#include "Player.hpp"
#include "Inventory.hpp"
#include "Enemy.hpp"
#include "CombatScene.hpp"
#include "BlackSmith.hpp"
#include "Market.hpp"
#include "HUD.hpp"

using namespace Game;

Board board;
GameView gameView;
EventCellManager eventCellManager;

AnimationManager animPlayer = AnimationManager("Assets/Hero/Sprite_Sheet_Hero.png", board.m_board[0].position, 4, 3, 47, 59, IDLE_PLAYER, 0.15f, true, true);
Player player(100, 0, animPlayer, "Assets/Background/background_3.png");
HUDManager hud;

InventoryManager inventoryManager("Assets/Inventory/BaseUI_2.png");

CombatScene combatScene;
BlackSmith blackSmith;

AnimationManager animDice = AnimationManager("Assets/DDE.png", board.m_board[0].position, 8, 8, 32, 32, 0, 0.05f, true, true);
Dice dice(animDice, true);
Dice dice2(animDice, false);

static EquipmentDataManager equipmentDataManager;
static LootableEquipmentManager lootableEquipmentManager = LootableEquipmentManager(&equipmentDataManager);

MarketPlace market;



sf::Music musicGame("Assets/Sound and Music/Music Game.ogg");

sf::SoundBuffer positiveBuffer("Assets/Sound and Music/positiveSound.ogg");
sf::Sound positiveSound(positiveBuffer);
sf::SoundBuffer negativeBuffer("Assets/Sound and Music/negativeSound.ogg");
sf::Sound negativeSound(negativeBuffer);


void Game::Load()
{
	lootableEquipmentManager.LoadLootableEquipmentManager(&equipmentDataManager);
	Equipment::LoadEquipmentLink(&equipmentDataManager, &lootableEquipmentManager);

	DroppableEquipment tempbaseSword3({ SWORD,3,COMMON_RARITY });
	Equipment* baseSword3 = new Equipment(tempbaseSword3);
	Equipment::lootableEquipmentManager->DeleteEquipmentFromLootTable(tempbaseSword3);

	DroppableEquipment tempbaseShield1({ SHIELD, 1, COMMON_RARITY });
	Equipment* baseShield1 = new Equipment(tempbaseShield1);
	Equipment::lootableEquipmentManager->DeleteEquipmentFromLootTable(tempbaseShield1);

	DroppableEquipment tempbaseChestplate2({ CHESTPLATE,2,COMMON_RARITY });
	Equipment* baseChestplate2 = new Equipment(tempbaseChestplate2);
	Equipment::lootableEquipmentManager->DeleteEquipmentFromLootTable(tempbaseChestplate2);

	DroppableEquipment tempbaseHelmet2({ HELMET,2,COMMON_RARITY });
	Equipment* baseHelmet2 = new Equipment(tempbaseHelmet2);
	Equipment::lootableEquipmentManager->DeleteEquipmentFromLootTable(tempbaseHelmet2);

	//DroppableEquipment tempbaseSpikeShield2({ SPIKE_SHIELD,2,COMMON_RARITY });
	//Equipment* baseSpikeShield2 = new Equipment(tempbaseSpikeShield2);
	//Equipment::lootableEquipmentManager->DeleteEquipmentFromLootTable(tempbaseSpikeShield2);

	//DroppableEquipment tempbaseSpikeShield3({ SPIKE_SHIELD,3,COMMON_RARITY });
	//Equipment* baseSpikeShield3 = new Equipment(tempbaseSpikeShield3);
	//Equipment::lootableEquipmentManager->DeleteEquipmentFromLootTable(tempbaseSpikeShield3);

	inventoryManager.SendToInventory(baseSword3);
	inventoryManager.SendToInventory(baseShield1);
	inventoryManager.SendToInventory(baseChestplate2);
	inventoryManager.SendToInventory(baseHelmet2);
	//inventoryManager.SendToInventory(baseSpikeShield2);
	//inventoryManager.SendToInventory(baseSpikeShield3);

	inventoryManager.SetPosition(sf::Vector2f(SCREEN_WIDTH * 1.5f, SCREEN_HEIGHT * 0.5f));
	combatScene.setPosition(sf::Vector2f(SCREEN_WIDTH * 1.5, SCREEN_HEIGHT * 1.5));

	/*std::cout << "Type: " << RandomEquipment->GetType() << std::endl;
	std::cout << "Rarity: " << RandomEquipment->GetRarity() << std::endl;
	std::cout << "Damage: " << RandomEquipment->GetDamage() << std::endl;*/

	gameView.viewPlayer = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewHUD = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), sf::Vector2f(SCREEN_WIDTH * 2.5f, SCREEN_HEIGHT * 1.5f), sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewBoard = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 }), board.GetBoardCenterPosition(), sf::FloatRect({ 0.75f, 0 }, { 0.25f, 0.25f }));
	gameView.viewMarket = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), sf::Vector2f(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 2.5f), sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewBattle = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), sf::Vector2f(SCREEN_WIDTH * 1.5f, SCREEN_HEIGHT * 1.5f), sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewInventory = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), sf::Vector2f(SCREEN_WIDTH * 1.5f, SCREEN_HEIGHT * 0.5f), sf::FloatRect({ 0,0 }, { 1, 1 }));
	gameView.viewPotion = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), sf::Vector2f(SCREEN_WIDTH * 2.5f, SCREEN_HEIGHT * 0.5f), sf::FloatRect({ 0,0 }, { 1, 1 }));
	gameView.viewMap = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewSmith = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), sf::Vector2f(SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 1.5f), sf::FloatRect({ 0, 0 }, { 1, 1 }));

	player.GetAnimation().GetSprite().setPosition(board.m_board[0].position);
	player.GetAnimation().GetSprite().setScale({ -1, 1 });
	player.potionManager->LoadPotion();

	dice.GetAnimation().UpdateAnimation(0.000001f);
	dice.GetAnimation().GetSprite().setOrigin({ dice.GetAnimation().GetSprite().getGlobalBounds().size.x / 2, dice.GetAnimation().GetSprite().getGlobalBounds().size.y / 2 });
	dice.GetAnimation().GetSprite().setOrigin({ dice.GetAnimation().GetSprite().getGlobalBounds().size.x / 2, dice.GetAnimation().GetSprite().getGlobalBounds().size.y / 2 });

	dice2.GetAnimation().UpdateAnimation(0.000001f);
	dice2.GetAnimation().GetSprite().setOrigin({ dice.GetAnimation().GetSprite().getGlobalBounds().size.x / 2, dice.GetAnimation().GetSprite().getGlobalBounds().size.y / 2 });
	dice2.GetAnimation().GetSprite().setOrigin({ dice.GetAnimation().GetSprite().getGlobalBounds().size.x / 2, dice.GetAnimation().GetSprite().getGlobalBounds().size.y / 2 });




	board.NewBoardRound();

	gameView.inGameState = IN_BOARD;


	musicGame.setLooping(true);
	musicGame.setVolume(50.f);
	musicGame.play();

}

void Game::PollEvent(sf::RenderWindow& _window)
{
	while (const std::optional event = _window.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
		{
			_window.close();
		}
		else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
		{
			switch (keyPressed->scancode)
			{
			case sf::Keyboard::Scancode::Escape:
				switch (gameView.inGameState)
				{
				case Game::IN_MARKET:
					gameView.inGameState = IN_BOARD;
					player.FullHealPlayer();
					market.ExitMarket(lootableEquipmentManager, player, combatScene);
					break;
				case Game::IN_SMITH:
					gameView.inGameState = IN_BOARD;
					blackSmith.ExitBlackSmith(&inventoryManager);
					break;
				case Game::IN_BATTLE:
					break;
				default:
					break;
				}
				break;
			case sf::Keyboard::Scancode::Backspace:
				_window.close();
				break;
			case sf::Keyboard::Scancode::M:
				inventoryManager.SetRandomEquipementFromLootable(lootableEquipmentManager, player);
				break;
			case sf::Keyboard::Scancode::F:
				gameView.inGameState = IN_SMITH;
				break;
			case sf::Keyboard::Scancode::L:
				player.AddCoins(9999);
				break;
			case sf::Keyboard::Scancode::N:
				eventCellManager.DrawCoinCell(player);
				break;
			case sf::Keyboard::Scancode::C:
				gameView.inGameState = IN_MARKET;
				market.EnterMarket(lootableEquipmentManager, &inventoryManager, player);
				break;
			default:
				break;
			}
		}
	}
}

void Game::LaunchCellEvent()
{

	cout << player.GetCaseIndex() << endl;
	

	if(player.GetSemiTurnCount() >= 4 )


		switch (board.m_board.at(player.GetCaseIndex()).type)
		{
		case MARKET:
			//Temporary function
			if (!player.GetIsMoving())
			{
				if (!player.GetIsInMarket())
				{
					player.SetIsInMarket(true);
					market.EnterMarket(lootableEquipmentManager, &inventoryManager, player);
					gameView.inGameState = IN_MARKET;
				}
			}

			break;
		case SMITH:

			if (!player.GetIsMoving())
			{
				if (!player.GetIsInBlackSmith())
				{
					gameView.inGameState = IN_SMITH;
					player.SetIsInBlackSmith(true);
				}
			}
			break;
		case ENEMY:

			if (!player.GetIsMoving())
			{
				if (!player.GetInCurrentBattleState())
				{
					if (player.GetAnimation().GetCurrentState() != WALK_PLAYER)
					{
						player.IncrementationTimerTransitionBoardToFight(0.016f);

						if (player.GetTimerTransitionBoardToFight() > 0.2f)
						{
							combatScene.LaunchBattle(player);
							dice.GetAnimation().SetCurrentState(0);
							dice2.GetAnimation().SetCurrentState(0);
							gameView.inGameState = IN_BATTLE;
							player.SetTimerTransitionBoardToFight(0.0f);
							player.SetInCurrentBattleState(true);
						}

					}

				}
			}
			break;
		case BUFF:
			if (!player.GetIsMoving())
			{
				if (!player.GetInCurrentCellState())
				{
					positiveSound.play();
					eventCellManager.DrawEventCell(player, dice, inventoryManager, lootableEquipmentManager, true);
					player.SetInCurrentCellState(true);
				}
			}
			break;
		case DEBUFF:

			if (!player.GetIsMoving())
			{
				if (!player.GetInCurrentCellState())
				{
					negativeSound.play();
					player.IncrementationTimerTransitionBoardToFight(0.016f);

					if (player.GetTimerTransitionBoardToFight() > 0.2f)
					{
						if (eventCellManager.DrawEventCell(player, dice, inventoryManager, lootableEquipmentManager, false))
						{
							dice.GetAnimation().SetCurrentState(0);
							dice2.GetAnimation().SetCurrentState(0);
							combatScene.LaunchBattle(player);
							player.GetAnimation().SetCurrentState(IDLE_PLAYER);
							gameView.inGameState = IN_BATTLE;
							player.SetTimerTransitionBoardToFight(0.0f);

						}
						player.SetInCurrentCellState(true);
					}

				}
			}
			break;
		case GOLD:
			if (!player.GetIsMoving())
			{
				if (!player.GetInCurrentCellState())
				{
					cout << "The test" << endl;
					eventCellManager.DrawCoinCell(player);
					player.SetInCurrentCellState(true);
				}
			}
			break;
		case MINI_BOSS:
			if (!player.GetIsMoving())
			{
				if (!player.GetInCurrentBattleState())
				{
					if (player.GetAnimation().GetCurrentState() != WALK_PLAYER)
					{
						player.IncrementationTimerTransitionBoardToFight(0.016f);

						if (player.GetTimerTransitionBoardToFight() > 0.2f)
						{
							combatScene.LaunchBattle(player);
							dice.GetAnimation().SetCurrentState(0);
							dice2.GetAnimation().SetCurrentState(0);
							gameView.inGameState = IN_BATTLE;
							player.SetTimerTransitionBoardToFight(0.0f);
							player.SetInCurrentBattleState(true);
						}

					}

				}
			}
			break;
		case FOUNTAIN:
			player.FillPotion(true);
			break;
		default:
			break;
		}
	}

void Game::Update(sf::RenderWindow& _window, float _dt)
{
	_window.setView(gameView.viewInventory);
	inventoryManager.Update(_window, _dt, &player);

	if (player.GetDiceAmount() >= 2)
	{
		dice2.SetDiceActivate(true);
	}

	if (player.hasExitedMarket)
	{
		if (player.GetSemiTurnCount() == 4 || player.GetSemiTurnCount() == 8)
		{
			cout << "IN_BATTLE TEST" << endl;
			gameView.inGameState = IN_BATTLE;

		}
		else
		{
			gameView.inGameState = IN_BOARD;

		}player.hasExitedMarket = false;
	}

	//sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	//sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);
	//cout << player.potionInventory.size() << endl;

	LaunchCellEvent();
	eventCellManager.updateEventCellManager(_dt);

	switch (gameView.inGameState)
	{
	case IN_BOARD:
		_window.setView(gameView.viewPlayer);
		dice.GetAnimation().GetSprite().setPosition({ player.GetAnimation().GetSprite().getPosition().x, player.GetAnimation().GetSprite().getPosition().y - 70.f });

		dice.DisplayDiceValue(_dt, (KEY(KEY_CHOICE::Space)));


		board.Update(_dt);
		_window.setView(gameView.viewPotion);
		player.Update(_dt, dice, gameView.viewPlayer, board.m_board, gameView.inGameState);
		player.Update(_window);

		if (player.GetCaseIndex() != 20)
		{
			player.SetIsInBlackSmith(false);
		}

		if (player.GetCaseIndex() != 0 && player.GetStepCount() > 1)
		{
			player.SetIsInMarket(false);
		}


		if (player.GetBossWin())
		{
			SetGameState(MENU);
		}


		break;
	case IN_MARKET:
		_window.setView(gameView.viewMarket);
		market.IncrementeTimerMarketIsActive(_dt);

		if (market.GetTimerMarketIsActive() < 0.03f)
		{
			market.EnterMarket(lootableEquipmentManager, &inventoryManager, player);
			market.SetMarketActivate(true);
			player.SetIsInMarket(true);
		}
		else if (market.GetTimerMarketIsActive() > 0.03f && market.GetMarketIsActive() && KEY(KEY_CHOICE::Escape))
		{
			board.NewBoardRound();
			board.SetBoardPosition();

			market.ExitMarket(lootableEquipmentManager, player, combatScene);
			
		}

		market.Update(_window, lootableEquipmentManager, &inventoryManager, player, _dt);
		break;
	case IN_SMITH:
		_window.setView(gameView.viewSmith);
		blackSmith.IncrementeTimerBlackSmithActivate(_dt);

		if (blackSmith.GetTimerBlackSmithActivate() < 0.03f)
		{
			player.SetIsInBlackSmith(true);
			blackSmith.SetBlackSmithActivate(true);
		}
		else if (!blackSmith.GetBlackSmithActivate() && blackSmith.GetTimerBlackSmithActivate() > 0.03f)
		{
			gameView.inGameState = IN_BOARD;
		}

		blackSmith.UpdateBlackSmith(_window, _dt, &inventoryManager, player);

		break;
	case IN_BATTLE:
		_window.setView(gameView.viewBattle);

		player.Update(_dt, dice, gameView.viewPlayer, board.m_board, gameView.inGameState);
		_window.setView(gameView.viewPotion);
		player.Update(_window);
		_window.setView(gameView.viewBattle);
		combatScene.Update(_window, _dt, player, dice, dice2, inventoryManager);

		if (combatScene.IsVictory())
		{
			combatScene.EndCombat(player, inventoryManager, lootableEquipmentManager);
			player.GetAnimation().GetSprite().setPosition(board.m_board[player.GetCaseIndex()].position);
			gameView.inGameState = IN_BOARD;
			player.GetAnimation().GetSprite().setScale(player.GetTempScale());
		}

		if (combatScene.IsDefeat())
		{
			combatScene.EndCombat(player, inventoryManager, lootableEquipmentManager);
			player.GetAnimation().GetSprite().setPosition(board.m_board[player.GetCaseIndex()].position);
			gameView.inGameState = IN_BOARD;
			player.GetAnimation().GetSprite().setScale(player.GetTempScale());
		}

		break;
	default:
		break;
	}
	_window.setView(gameView.viewHUD);
	hud.Update(player.GetHP(), player.maxHP, player.GetDamage(), player.GetBlockPoint(), player.GetCoins(), _window);
}

void Game::Draw(sf::RenderWindow& _window)
{
	_window.setView(gameView.viewPlayer);
	board.Draw(_window);

	player.Draw(_window);
	dice.Draw(_window);

	switch (gameView.inGameState)
	{
	case IN_BOARD:
		_window.setView(gameView.viewBoard);
		board.Draw(_window);
		_window.setView(gameView.viewPotion);
		player.potionManager->Draw(_window);
		_window.setView(gameView.viewInventory);
		inventoryManager.Draw(_window);
		eventCellManager.DrawEventCellManager(_window);
		_window.setView(gameView.viewPotion);
		player.potionManager->Draw(_window);
		break;

	case IN_MARKET:
		_window.setView(gameView.viewMarket);
		market.Draw(_window);
		_window.setView(gameView.viewInventory);
		inventoryManager.Draw(_window);
		break;
	case IN_SMITH:
		_window.setView(gameView.viewSmith);
		blackSmith.DrawBlackSmith(_window);
		_window.setView(gameView.viewInventory);
		inventoryManager.Draw(_window);
		break;
	case IN_BATTLE:
		_window.setView(gameView.viewBattle);
		combatScene.Draw(_window, player, dice, dice2);
		player.Draw(_window);
		_window.setView(gameView.viewPotion);
		player.potionManager->Draw(_window);
		_window.setView(gameView.viewInventory);
		inventoryManager.Draw(_window);

		break;
	default:
		break;
	}
	_window.setView(gameView.viewHUD);
	hud.Draw(_window);
}

void Game::CleanUp()
{

}

sf::View GameView::CreateView(sf::FloatRect viewSize, sf::Vector2f centerPosition, sf::FloatRect viewPort)
{
	sf::View tempView(viewSize);
	tempView.setCenter(centerPosition);
	tempView.setViewport(viewPort);

	return tempView;
}

