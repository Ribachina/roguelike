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
	class MainMenuScene;

	class DeveloperLevel : public Scene
	{
	  public:
		void Start() override;
		void Restart() override;
		void Stop() override;

		void SetMainMenu(MainMenuScene* scene);

	  private:
		friend class MazeGenerator;

		std::shared_ptr<Player> player;
		std::vector<std::shared_ptr<Enemy>> enemies; // Противники на уровне

		std::vector<std::shared_ptr<Wall>> walls;
		std::vector<std::shared_ptr<Floor>> floors;

		void SpawnWeaponPickup(const WeaponData& data, float x, float y);

		MainMenuScene* mainMenuScene = nullptr; // Невладеющий указатель на главное меню
	};
}