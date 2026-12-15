#include "Game.h"
#include "Board.hpp"
#include "EventCell.hpp"
#include "Player.hpp"
#include "Inventory.hpp"
#include "Enemy.hpp"
#include "CombatScene.hpp"
#include "BlackSmith.hpp"
#include "Market.h"


using namespace Game;

Board board;
GameView gameView;
EventCellManager eventCellManager;

AnimationManager animPlayer = AnimationManager("Assets/Player/Sprite_Sheet_Hero.png", board.m_board[0].position, 4, 3, 47, 59, IDLE_PLAYER, 0.15f, true, true);
Player player(100, 20, animPlayer, "Assets/Background/background_3.png");

InventoryManager inventoryManager("Assets/EquippedInventory/BaseUI_2.png");

CombatScene combatScene;
BlackSmith blackSmith;

AnimationManager animDice = AnimationManager("Assets/DDE.png", board.m_board[0].position, 8, 8, 32, 32, 0, 0.05f, true, true);
Dice dice(animDice);
Dice dice2(animDice);

static EquipmentDataManager equipmentDataManager;
static LootableEquipmentManager lootableEquipmentManager = LootableEquipmentManager(&equipmentDataManager);

MarketPlace market;

void Game::Load()
{
	lootableEquipmentManager.LoadLootableEquipmentManager(&equipmentDataManager);
	Equipment::LoadEquipmentLink(&equipmentDataManager, &lootableEquipmentManager);

	//====TEST AREA====
	Equipment* RandomEquipment = new Equipment(lootableEquipmentManager.LootableEquipmentManager::LootRandomEquipment());
	Equipment* RandomEquipment2 = new Equipment(lootableEquipmentManager.LootableEquipmentManager::LootRandomEquipment());

	inventoryManager.SendToInventory(RandomEquipment);
	inventoryManager.SendToInventory(RandomEquipment2);


	inventoryManager.SetPosition(sf::Vector2f(SCREEN_WIDTH * 1.5f, SCREEN_HEIGHT * 0.5f));
	combatScene.setPosition(sf::Vector2f(SCREEN_WIDTH * 1.5, SCREEN_HEIGHT * 1.5));

	/*std::cout << "Type: " << RandomEquipment->GetType() << std::endl;
	std::cout << "Rarity: " << RandomEquipment->GetRarity() << std::endl;
	std::cout << "Damage: " << RandomEquipment->GetDamage() << std::endl;*/

	gameView.viewPlayer = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewHUD = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), sf::Vector2f(SCREEN_WIDTH * 2.5f, SCREEN_HEIGHT * 1.5f), sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewBoard = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 }), board.GetBoardCenterPosition(), sf::FloatRect({ 0.75f, 0 }, { 0.25f, 0.25f }));
	gameView.viewMarket = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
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
	//StartBattle({
	//EnemyClass(animRat, ENRAGED_RAT),
	//EnemyClass(animBunnySlime, SLIME_BEAR),
	//EnemyClass(animGoblinShaman, GOBLIN_SHAMAN),
	//EnemyClass(animGoblin, GOBLIN)
	//	});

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
					break;
				case Game::IN_SMITH:
					gameView.inGameState = IN_BOARD;
					blackSmith.ExitBlackSmith(&inventoryManager);
					break;
				case Game::IN_BATTLE:
					break;
				default:
					SetGameState(MENU);
					break;
				}
				break;
			case sf::Keyboard::Scancode::P:
				inventoryManager.SetRandomEquipementFromLootable(lootableEquipmentManager, player);
				break;
			case sf::Keyboard::Scancode::F:
				gameView.inGameState = IN_SMITH;
				break;
			default:
				break;
			}
		}
	}
}

void Game::LaunchCellEvent()
{
	if (!player.GetIsMoving())
	{
		switch (board.m_board.at(player.GetCaseIndex()).type)
		{
		case MARKET:

			if (player.GetStepCount() > 0 && !player.GetIsInMarket())
			{
				gameView.inGameState = IN_MARKET;
			}

			break;
		case SMITH:

			if (!player.GetIsInBlackSmith())
			{
				gameView.inGameState = IN_SMITH;
			}

			break;
		case ENEMY:
			break;
			if (player.GetAnimation().GetCurrentState() == WALK_PLAYER)
				if (!player.GetInCurrentCellState())
				{
					if (player.GetAnimation().GetCurrentState() == WALK_PLAYER)
					{
						player.GetAnimation().SetCurrentState(IDLE_ENEMY);
					}

					switch (player.Getlevel())
					{
					case 0:
					case 1:
						StartBattle({ EnemyClass(animGoblinShaman, GOBLIN_SHAMAN) });
						break;
					case 2:
						StartBattle({ EnemyClass(animGoblinShaman, GOBLIN_SHAMAN), EnemyClass(animGoblinShaman, GOBLIN_SHAMAN) });
						break;
					case 3:
						StartBattle({ EnemyClass(animSkeleton, SKELETON), EnemyClass(animGoblinShaman, GOBLIN_SHAMAN), EnemyClass(animGoblinShaman, GOBLIN_SHAMAN) });
						break;
					case 4:
						StartBattle({ EnemyClass(animSkeleton, SKELETON), EnemyClass(animSkeleton, SKELETON), EnemyClass(animGoblinShaman, GOBLIN_SHAMAN) });
						break;
					case 5:
						StartBattle({ EnemyClass(animWarrior, WARRIOR_GOBLIN) });
						break;
					case 6:
						StartBattle({ EnemyClass(animWarrior, WARRIOR_GOBLIN), EnemyClass(animSkeleton, SKELETON) });
						break;
					case 7:
						StartBattle({ EnemyClass(animRat, ENRAGED_RAT), EnemyClass(animSkeleton, SKELETON) });
						break;
					case 8:
						StartBattle({ EnemyClass(animRat, ENRAGED_RAT), EnemyClass(animRat, ENRAGED_RAT), EnemyClass(animWarrior, WARRIOR_GOBLIN) });
						break;
					case 9:
						StartBattle({ EnemyClass(animRat, ENRAGED_RAT), EnemyClass(animRat, ENRAGED_RAT), EnemyClass(animRat, ENRAGED_RAT) });
						break;
					default:
						break;
					}
					break;
				
		
		case BUFF:

			if (!player.GetInCurrentCellState())
			{
<<<<<<< HEAD
				cout << "The test" << endl;
				eventCellManager.DrawEventCell(player, dice, inventoryManager, lootableEquipmentManager);
				player.SetInCurrentCellState(true);
=======
				if (player.GetAnimation().GetCurrentState() == WALK_PLAYER)
				{
					player.GetAnimation().SetCurrentState(IDLE_ENEMY);
				}

				combatScene.LaunchBattle(player);
				gameView.inGameState = IN_BATTLE;

				break;
	case BUFF:

		if (!player.GetInCurrentCellState())
		{
			cout << "The test" << endl;
			eventCellManager.DrawEventCell(player, dice, inventoryManager, lootableEquipmentManager, combatScene, true);
			player.SetInCurrentCellState(true);
		}
		break;
	case DEBUFF:
		if (!player.GetInCurrentCellState())
		{
			cout << "The test" << endl;
			if (eventCellManager.DrawEventCell(player, dice, inventoryManager, lootableEquipmentManager, combatScene, false));
			{
				gameView.inGameState = IN_BATTLE;
			}
			player.SetInCurrentCellState(true);
		}
		break;
	case GOLD:
		if (!player.GetInCurrentCellState())
		{
			cout << "The test" << endl;
			eventCellManager.DrawCoinCell(player);
			player.SetInCurrentCellState(true);
		}
		break;
	case MINI_BOSS:
		break;
	case FOUNTAIN:
		break;
	default:
		break;
>>>>>>> main
			}
			break;
		case DEBUFF:
			if (!player.GetInCurrentCellState())
			{
				cout << "The test" << endl;
				eventCellManager.DrawEventCell(player, dice, inventoryManager, lootableEquipmentManager, false);
				player.SetInCurrentCellState(true);
			}
			break;
		case GOLD:
			if (!player.GetInCurrentCellState())
			{
				cout << "The test" << endl;
				eventCellManager.DrawCoinCell(player);
				player.SetInCurrentCellState(true);
			}
			break;
		case MINI_BOSS:
			break;
		case FOUNTAIN:
			break;
		default:
			break;
				}
		}
	}
}

void Game::Update(sf::RenderWindow& _window, float _dt)
{



	_window.setView(gameView.viewInventory);
	inventoryManager.Update(_window, _dt, &player);

	//sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	//sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);
	//cout << player.potionInventory.size() << endl;

	LaunchCellEvent();

	switch (gameView.inGameState)
	{
	case IN_BOARD:
		_window.setView(gameView.viewPlayer);
		dice.GetAnimation().GetSprite().setPosition({ player.GetAnimation().GetSprite().getPosition().x, player.GetAnimation().GetSprite().getPosition().y - 70.f });

		dice.DisplayDiceValue(_dt, (KEY(KEY_CHOICE::Space)));

		player.Update(_dt, dice, gameView.viewPlayer, board.m_board, gameView.inGameState);
		_window.setView(gameView.viewPotion);
		player.Update(_window);
		break;
	case IN_MARKET:
		_window.setView(gameView.viewMarket);
		market.IncrementeTimerMarketIsActive(_dt);

		if (market.GetTimerMarketIsActive() < 0.03f)
		{
			market.ActivateMarket(true);
			player.SetIsInMarket(true);
		}
		else if (market.GetTimerMarketIsActive() > 0.03f && !market.GetMarketIsActive())
		{
			gameView.inGameState = IN_BOARD;
		}

		market.Update();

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

		combatScene.Update(_window, _dt, player, dice, dice2, inventoryManager);

		if (combatScene.IsVictory())
		{
			combatScene.EndCombat(player);
			player.GetAnimation().GetSprite().setPosition(board.m_board[player.GetCaseIndex()].position);
			gameView.inGameState = IN_BOARD;
<<<<<<< HEAD
			// J'ai pas encore fait le truc de récompenses 8==>
=======
			player.GetAnimation().GetSprite().setScale(player.GetTempScale());

			// J'ai pas encore fait le truc de récompenses :c
>>>>>>> main
		}

		break;
	default:
		break;
	}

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
		_window.setView(gameView.viewPotion);
		player.potionManager->Draw(_window);
		break;

	case IN_MARKET:
		market.Draw(_window);
		_window.setView(gameView.viewMarket);
		break;
	case IN_SMITH:
		_window.setView(gameView.viewSmith);
		blackSmith.DrawBlackSmith(_window);
		_window.setView(gameView.viewPotion);
		player.potionManager->Draw(_window);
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

