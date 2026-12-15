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

AnimationManager animGoblin = AnimationManager("Assets/Enemy/Sprite_Sheet_Goblin.png", sf::Vector2f(0, 0), 4, 2, 40, 40, IDLE_ENEMY, 0.15f, true, true);
AnimationManager animGoblinShaman = AnimationManager("Assets/Enemy/Sprite_Sheet_GoblinShaman.png", sf::Vector2f(0, 0), 4, 1, 40, 48, IDLE_ENEMY, 0.15f, true, true);
AnimationManager animRat = AnimationManager("Assets/Enemy/Sprite_Sheet_Rat.png", sf::Vector2f(0, 0), 4, 2, 102, 39, IDLE_ENEMY, 0.15f, true, true);
AnimationManager animBossKing = AnimationManager("Assets/Enemy/animation_miniboss_rat_attaque.png", sf::Vector2f(0, 0), 11, 1, 181, 125, IDLE_ENEMY, 0.15f, true, true);
AnimationManager animBunnySlime = AnimationManager("Assets/Enemy/Bunny_Slime_Anim.png", sf::Vector2f(0, 0), 7, 2, 90, 64, IDLE_ENEMY, 0.15f, true, true);

CombatScene combatScene;
BlackSmith blackSmith;

AnimationManager animDice = AnimationManager("Assets/DDE.png", board.m_board[0].position, 8, 8, 32, 32, 0, 0.05f, true, true);
Dice dice(animDice);

AnimationManager animCursor = AnimationManager("Assets/Battle_Cursor-Anim.png", sf::Vector2f(0, 0), 6, 0, 18, 18, 0, 0.1f, true, true);
Cursor cursor(animCursor);


static EquipmentDataManager equipmentDataManager;
static LootableEquipmentManager lootableEquipmentManager = LootableEquipmentManager(&equipmentDataManager);

MarketPlace market;

static void StartBattle(const std::vector<EnemyClass>& _enemies)
{
	combatScene.StartCombat(_enemies, cursor);
	gameView.inGameState = IN_BATTLE;
}

void Game::Load()
{
	lootableEquipmentManager.LoadLootableEquipmentManager(&equipmentDataManager);
	Equipment::LoadEquipmentLink(&equipmentDataManager, &lootableEquipmentManager);

	//====TEST AREA====
	Equipment* RandomEquipment = new Equipment(lootableEquipmentManager.LootableEquipmentManager::LootRandomEquipment());
	Equipment* RandomEquipment2 = new Equipment(lootableEquipmentManager.LootableEquipmentManager::LootRandomEquipment());

	inventoryManager.SendToInventory(RandomEquipment);
	inventoryManager.SendToInventory(RandomEquipment2);


	StartBattle({
		EnemyClass(animRat, ENRAGED_RAT),
		EnemyClass(animBunnySlime, SLIME_BEAR),
		EnemyClass(animGoblinShaman, GOBLIN_SHAMAN),
		EnemyClass(animGoblin, GOBLIN)
		});
	inventoryManager.SetPosition(sf::Vector2f(SCREEN_WIDTH * 1.5f, SCREEN_HEIGHT * 0.5f));
	combatScene.setPosition(sf::Vector2f(SCREEN_WIDTH * 1.5, SCREEN_HEIGHT * 1.5));


	/*std::cout << "Type: " << RandomEquipment->GetType() << std::endl;
	std::cout << "Rarity: " << RandomEquipment->GetRarity() << std::endl;
	std::cout << "Damage: " << RandomEquipment->GetDamage() << std::endl;*/


	inventoryManager.SetPosition(sf::Vector2f(SCREEN_WIDTH * 1.5, SCREEN_HEIGHT * 0.5));

	gameView.viewPlayer = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
	gameView.viewUI = gameView.CreateView(sf::FloatRect({ 0, 0 }, { SCREEN_WIDTH / 4, SCREEN_HEIGHT / 4 }), board.m_board[0].position, sf::FloatRect({ 0, 0 }, { 1, 1 }));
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

	board.NewBoardRound();


	gameView.inGameState = IN_BOARD;

}

void Game::PollEvent(sf::RenderWindow& _window)
{
	while (const std::optional event = _window.pollEvent())
	{
		if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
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
					break;
				case Game::IN_BATTLE:
					break;
				default:
					SetGameState(MENU);
					break;
				}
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


void Game::Update(sf::RenderWindow& _window, float _dt)
{
	_window.setView(gameView.viewInventory);
	inventoryManager.Update(_window, _dt);
	_window.setView(gameView.viewPotion);

	//sf::Vector2i pixelPos = sf::Mouse::getPosition(_window);
	//sf::Vector2f worldPos = _window.mapPixelToCoords(pixelPos);

	switch (gameView.inGameState)
	{
	case IN_BOARD:
		//dice.Update(_dt, { player.GetAnimation().GetSprite().getPosition().x, player.GetAnimation().GetSprite().getPosition().y - 70.f }, player.GetIsMoving());
		_window.setView(gameView.viewPlayer);
		dice.GetAnimation().GetSprite().setPosition({ player.GetAnimation().GetSprite().getPosition().x, player.GetAnimation().GetSprite().getPosition().y - 70.f });
		dice.DisplayDiceValue(_dt, (KEY(KEY_CHOICE::Space)));

		player.Update(_dt, dice, gameView.viewPlayer, board.m_board, gameView.inGameState, _window);
		_window.setView(gameView.viewPotion);
		player.Update(_window);

		//player.MovePlayer(_dt, 4, gameView.viewPlayer, player.GetCaseIndex(), board.m_board);
		break;
	case IN_MARKET:



		break;
	case IN_SMITH:
		//std::cout << "UpdateBlackSmith" << std::endl;
		_window.setView(gameView.viewSmith);
		blackSmith.UpdateBlackSmith(_window, _dt, &inventoryManager, player);

		break;
	case IN_BATTLE:
		combatScene.Update(_window, _dt, player, dice, cursor, inventoryManager);
		_window.setView(gameView.viewBattle);
		player.Update(_dt, dice, gameView.viewPlayer, board.m_board, gameView.inGameState, _window);
		cursor.Update(_dt);

		if (combatScene.IsVictory())
		{
			combatScene.EndCombat(player);
			player.GetAnimation().GetSprite().setPosition(board.m_board[player.GetCaseIndex()].position);
			gameView.inGameState = IN_BOARD;
			// J'ai pas encore fait le truc de récompenses :c
		}
		break;
		//case IN_MAP:
		//	break;
	default:
		break;
	}

}

void Game::Draw(sf::RenderWindow& _window)
{
	_window.setView(gameView.viewPlayer);
	board.draw(_window);

	player.Draw(_window);
	dice.Draw(_window);
	cursor.Draw(_window);


	switch (gameView.inGameState)
	{
	case IN_BOARD:
		_window.setView(gameView.viewBoard);
		board.draw(_window);
		_window.setView(gameView.viewPotion);
		player.potionManager->Draw(_window);
		_window.setView(gameView.viewInventory);
		inventoryManager.Draw(_window);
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
		combatScene.Draw(_window, player, dice, cursor);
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

void LaunchCellEvent()
{
	switch (board.m_board.at(player.GetCaseIndex()).type)
	{
	case MARKET:
		break;
	case SMITH:
		break;
	case ENEMY:
		StartBattle({ EnemyClass(animGoblin, GOBLIN) });
		break;
	case BUFF:
		eventCellManager.DrawEventCell(player, dice, inventoryManager, lootableEquipmentManager);
		break;
	case DEBUFF:
		eventCellManager.DrawEventCell(player, dice, inventoryManager, lootableEquipmentManager, false);
		break;
	case GOLD:
		eventCellManager.DrawCoinCell(player);
		break;
	case MINI_BOSS:
		break;
	case FOUNTAIN:
		break;
	default:
		break;
	}
}