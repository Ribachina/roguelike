#pragma once
#include <string>

namespace XYZRoguelike
{
	struct LevelConfig
	{
		std::string name = "Dungeon";
		int mazeWidth = 21;
		int mazeHeight = 13;
		float tileSize = 64.f;
		int ratCount = 3;
		int creeperCount = 2;
	};
}
