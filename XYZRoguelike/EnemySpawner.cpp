#include "EnemySpawner.h"
#include <utility>
#include <cstdlib>
#include "GameObject.h"
#include "TransformComponent.h"
#include <algorithm>
#include <cmath>

namespace XYZRoguelike
{
	EnemySpawner::EnemySpawner(std::vector<XYZEngine::Vector2Df> positions) : availablePositions(std::move(positions))
	{
	}

	std::vector<std::shared_ptr<Enemy>> EnemySpawner::SpawnEnemies(int count, const std::function<std::shared_ptr<Enemy>()>& factory)
	{
		std::vector<std::shared_ptr<Enemy>> enemies;

		if (count <= 0 || !factory)
		{
			return enemies;
		}

		for (int i = 0; i < count; i++)
		{
			if (availablePositions.empty())
			{
				break;
			}

			const auto index = std::rand() % availablePositions.size();
			const auto position = availablePositions[index];

			auto enemy = factory();
			if (!enemy)
			{
				continue;
			}

			auto transform = enemy->GetGameObject()->GetComponent<XYZEngine::TransformComponent>();
			transform->SetWorldPosition(position);

			enemies.push_back(std::move(enemy));

			availablePositions.erase(availablePositions.begin() + index);
		}

		return enemies;
	}
	void EnemySpawner::ExcludePositionNear(const XYZEngine::Vector2Df& center, float minDistance)
	{
		availablePositions.erase(std::remove_if(availablePositions.begin(), availablePositions.end(),
		                                        [&center, minDistance](const XYZEngine::Vector2Df& position)
		                                        {
			                                        const float differenceX = position.x - center.x;
			                                        const float differenceY = position.y - center.y;
			                                        const float distance = std::sqrt(differenceX * differenceX + differenceY * differenceY);

			                                        return distance < minDistance;
		                                        }),
		                         availablePositions.end());
	}
}