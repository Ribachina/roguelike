#pragma once

#include <iostream>
#include <array>
#include "Scene.h"
#include "Player.h"
#include "RatEnemy.h"
#include <vector>
#include "Wall.h"
#include "WeaponData.h"

using namespace XYZEngine;

namespace XYZRoguelike
{
	class MazeGenerator;
	class Floor;
	class Wall;

	class DeveloperLevel : public Scene
	{
	  public:
		void Start() override;
		void Restart() override;
		void Stop() override;

	  private:
		friend class MazeGenerator;

		std::shared_ptr<Player> player;
		std::shared_ptr<RatEnemy> ratEnemy;

		std::vector<std::shared_ptr<Wall>> walls;
		std::vector<std::shared_ptr<Floor>> floors;

		void SpawnWeaponPickup(const WeaponData& data, float x, float y);
	};
}