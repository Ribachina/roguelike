#include "DungeonLevel.h"
#include "ResourceSystem.h"
#include "Logger.h"
#include "MazeGenerator.h"
#include "GameObject.h"
#include "TransformComponent.h"
#include "WeaponPickupComponent.h"
#include "WeaponPresets.h"
#include "GameOverComponent.h"
#include "MainMenuScene.h"
#include "EnemySpawner.h"
#include "CreeperEnemy.h"
#include "RatEnemy.h"
#include "PlayerControllerComponent.h"
#include "LevelExitComponent.h"
#include "RenderLayer.h"

using namespace XYZEngine;

namespace XYZRoguelike
{
	void DungeonLevel::Start()
	{
		const auto& config = levelManager.GetCurrentConfig();
		LOG_INFO("Level started: " + config.name);

		// Настройки уровня
		

		MazeGenerator mazeGenerator(config.mazeWidth, config.mazeHeight, config.tileSize, this); // Генерируем окружение до создания игровых персонажей
		mazeGenerator.Generate();

		player = std::make_shared<Player>(); // Размещаем игрока внутри ПРОХОДИМЫХ клеток лабиринта
		auto playerTransform = player->GetGameObject()->GetComponent<XYZEngine::TransformComponent>();
		playerTransform->SetWorldPosition(config.tileSize, config.tileSize);

		EnemySpawner spawner(mazeGenerator.GetWalkablePositions());
		spawner.ExcludePositionNear(playerTransform->GetWorldPosition(), 256.f);

		enemies = spawner.SpawnEnemies(config.ratCount, []() { return std::make_shared<RatEnemy>(); });

		auto creepers = spawner.SpawnEnemies(config.creeperCount, []() { return std::make_shared<CreeperEnemy>(); });
		enemies.insert(enemies.end(), creepers.begin(), creepers.end());

		SpawnWeaponPickup(WeaponPresets::CreateDagger(), config.tileSize - 20.f, config.tileSize);
		SpawnWeaponPickup(WeaponPresets::CreateSword(), config.tileSize + 20.f, config.tileSize);

		sf::Music* gameMusic = XYZEngine::ResourceSystem::Instance()->GetMusic("music_game");
		if (gameMusic != nullptr)
		{
			gameMusic->setLoop(true);
			gameMusic->play();

			LOG_INFO("Game music started");
		}
		else
		{
			LOG_WARNING("Game music resource not founded");
		}

		auto gameOverObject = GameWorld::Instance()->CreateGameObject("GameOver"); // Создаём интерфейс окончания игры
		gameOverObject->SetRenderLayer(XYZEngine::RenderLayer::UI);
		auto gameOver = gameOverObject->AddComponent<GameOverComponent>();
		gameOver->SetPlayer(player->GetGameObject()); // Передаём игрока для отслеживания его состояния
		gameOver->SetMainMenuCallback(
		    [this]()
		    {
			    XYZEngine::GameWorld::Instance()->EnqueueAction(
			        [this]()
			        {
				        if (mainMenuScene != nullptr)
				        {
					        Stop();
					        mainMenuScene->Start();
				        }
			        });
		    });

		gameOver->SetRestartCallback([this]() { XYZEngine::GameWorld::Instance()->EnqueueAction([this]() { Restart(); }); });

		const auto freeTiles = mazeGenerator.GetWalkablePositions();
		const auto playerPosition = playerTransform->GetWorldPosition();

		XYZEngine::Vector2Df exitPosition{0.f, 0.f};
		float maxDistance = 0.f;

		for (const auto& position : freeTiles)
		{
			auto difference = position - playerPosition;
			const float distance = difference.GetLength();
			
			// Сраниваем расстояние. Обновляем дистанцию и позицию
			if (distance > maxDistance)
			{
				maxDistance = distance;
				exitPosition = position;
			}
		}

		if (maxDistance > 0.f) // Подходит ли клетка
		{
			SpawnLevelExit(exitPosition); // Создаём выход
		}
	}

	void DungeonLevel::Restart()
	{
		Stop();
		Start();
	}

	void DungeonLevel::Stop()
	{
		const auto& config = levelManager.GetCurrentConfig();
		LOG_INFO("Level stopped: " + config.name);

		sf::Music* gameMusic = XYZEngine::ResourceSystem::Instance()->GetMusic("music_game");
		if (gameMusic != nullptr)
		{
			gameMusic->stop();
		}

		GameWorld::Instance()->Clear();
		walls.clear();
		floors.clear();
		player.reset();
		enemies.clear();
	}

	void DungeonLevel::SetMainMenu(MainMenuScene* scene)
	{
		mainMenuScene = scene;
	}

	void DungeonLevel::StartNewGame()
	{
		levelManager.Reset();
		Start();
	}

	void DungeonLevel::GoToNextLevel()
	{
		if (!levelManager.HasNextLevel())
		{
			LOG_INFO("All levels completed");
			return;
		}
		
		Stop();
		levelManager.AdvanceToNextLevel();
		Start();
	}

	void DungeonLevel::SpawnWeaponPickup(const WeaponData& data, float x, float y)
	{
		auto pickup = GameWorld::Instance()->CreateGameObject(data.name);
		pickup->SetRenderLayer(XYZEngine::RenderLayer::Items);
		pickup->AddComponent<SpriteRendererComponent>();

		auto weaponPickup = pickup->AddComponent<WeaponPickupComponent>();
		if (!weaponPickup->SetWeaponData(data))
		{
			GameWorld::Instance()->DestroyGameObject(pickup);
			return;
		}

		auto transform = pickup->GetComponent<XYZEngine::TransformComponent>();
		transform->SetWorldPosition(x, y);
	}
	
	void DungeonLevel::SpawnLevelExit(const XYZEngine::Vector2Df& position)
	{
		auto texture = XYZEngine::ResourceSystem::Instance()->GetTextureShared("stairs_down");
		if (texture == nullptr)
		{
			LOG_ERROR("STAIRS texture not founded");
			return;
		}
		
		auto levelExit = GameWorld::Instance()->CreateGameObject("LevelExit");
		levelExit->SetRenderLayer(XYZEngine::RenderLayer::Items);

		auto render = levelExit->AddComponent<SpriteRendererComponent>();
		render->SetTexture(*texture);
		render->SetPixelSize(48, 48);
		
		auto transformLevelExit = levelExit->GetComponent<XYZEngine::TransformComponent>();
		if (transformLevelExit == nullptr)
		{
			return;
		}

		transformLevelExit->SetWorldPosition(position);
		
		auto addLevelExit = levelExit->AddComponent<LevelExitComponent>();
		addLevelExit->SetExitCallback([this]()
			{
			    XYZEngine::GameWorld::Instance()->EnqueueAction([this]()
				{
					GoToNextLevel();
				});
		    });
	}
}