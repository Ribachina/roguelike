#pragma once
#include <vector>
#include <memory>
#include <functional>
#include <Vector.h>
#include "Enemy.h"

namespace XYZRoguelike
{
	class EnemySpawner
	{
	  public:
		EnemySpawner(std::vector <XYZEngine::Vector2Df> positions);

		std::vector<std::shared_ptr<Enemy>> SpawnEnemies(int count, const std::function<std::shared_ptr<Enemy>()>& factory);
		void ExcludePositionNear(const XYZEngine::Vector2Df& center, float minDistance);

	  private:
		std::vector<XYZEngine::Vector2Df> availablePositions; // ƒоступные позиции дл€ размещение противников
	};
}

