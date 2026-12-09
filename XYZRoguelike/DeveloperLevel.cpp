#include "DeveloperLevel.h"
#include "ResourceSystem.h"
#include "Logger.h"
#include "MazeGenerator.h"
#include "GameObject.h"
#include "TransformComponent.h"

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
		ratEnemy = std::make_shared<RatEnemy>(); // Размещаем крысу внутри ПРОХОДИМЫХ клеток лабиринта

		auto playerTransform = player->GetGameObject()->GetComponent<XYZEngine::TransformComponent>();
		playerTransform->SetWorldPosition(tileSize, tileSize);

		auto ratTransform = ratEnemy->GetGameObject()->GetComponent<XYZEngine::TransformComponent>();
		ratTransform->SetWorldPosition((mazeWidth - 2) * tileSize, (mazeHeight - 2) * tileSize);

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
		ratEnemy.reset();
	}
} // namespace XYZRoguelike