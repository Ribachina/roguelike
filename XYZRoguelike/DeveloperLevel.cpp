#include "DeveloperLevel.h"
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

using namespace XYZEngine;

namespace XYZRoguelike
{
	void DeveloperLevel::Start()
	{
		LOG_INFO("Developer level started");

		// Настройки уровня
		constexpr int mazeWidth = 21;
		constexpr int mazeHeight = 13;
		constexpr float tileSize = 64.f;

		MazeGenerator mazeGenerator(mazeWidth, mazeHeight, tileSize,
		                            this); // Генерируем окружение до создания игровых персонажей
		mazeGenerator.Generate();

		player = std::make_shared<Player>();     // Размещаем игрока внутри ПРОХОДИМЫХ клеток лабиринта
		auto playerTransform = player->GetGameObject()->GetComponent<XYZEngine::TransformComponent>();
		playerTransform->SetWorldPosition(tileSize, tileSize);

		EnemySpawner spawner(mazeGenerator.GetWalkablePositions());
		spawner.ExcludePositionNear(playerTransform->GetWorldPosition(), 256.f);

		enemies = spawner.SpawnEnemies(3, []()
		{
			return std::make_shared<RatEnemy>();
		});

		auto creepers = spawner.SpawnEnemies(2, []() 
			{ 
				return std::make_shared<CreeperEnemy>(); 
			});
		enemies.insert(enemies.end(), creepers.begin(), creepers.end());

		SpawnWeaponPickup(WeaponPresets::CreateDagger(), tileSize - 20.f, tileSize);
		SpawnWeaponPickup(WeaponPresets::CreateSword(), tileSize + 20.f, tileSize);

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
	}

	void DeveloperLevel::Restart()
	{
		Stop();
		Start();
	}

	void DeveloperLevel::Stop()
	{
		LOG_INFO("Developer level stopped");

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

	void DeveloperLevel::SetMainMenu(MainMenuScene* scene)
	{
		mainMenuScene = scene;
	}

	void DeveloperLevel::SpawnWeaponPickup(const WeaponData& data, float x, float y)
	{
		auto pickup = GameWorld::Instance()->CreateGameObject(data.name);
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
}