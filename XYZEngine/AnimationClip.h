#pragma once
#include <string>

namespace XYZEngine
{
	struct AnimationClip
	{
		std::string textureMapName = "";
		int frameCount = 0;
		float frameDuration = 0.1f;
		bool loop = true;
	};
} // namespace XYZEngine