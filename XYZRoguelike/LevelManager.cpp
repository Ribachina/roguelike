#include "LevelManager.h"

namespace XYZRoguelike
{
	LevelManager::LevelManager()
	{
		levels.push_back({"Forgotten Catacombs", 21, 13, 64.f, 3, 0});
		levels.push_back({"Cursed Dungeon", 25, 17, 64.f, 2, 3});
		levels.push_back({"Dark Citadel", 31, 21, 64.f, 4, 4});
	}
	const LevelConfig& LevelManager::GetCurrentConfig() const
	{
		return levels.at(currentLevelIndex);
	}

	std::size_t LevelManager::GetCurrentLevelIndex() const
	{
		return currentLevelIndex;
	}

	bool LevelManager::HasNextLevel() const
	{
		return currentLevelIndex + 1 < levels.size();
	}

	bool LevelManager::AdvanceToNextLevel()
	{
		if (!HasNextLevel())
		{
			return false;
		}
			
		++currentLevelIndex;
		return true;
	}

	void LevelManager::Reset()
	{
		currentLevelIndex = 0;
	}
}
