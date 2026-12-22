#pragma once
#include <string>

namespace XYZEngine
{
	// Параметры спрайтовой анимации
	struct AnimationClip
	{
		std::string textureMapName = ""; // Имя карты тексутр в ResourceSYstem
		int frameCount = 0;              // Кол-во кадров анимации
		float frameDuration = 0.1f;      // ПРодолжительность одного кадра сек
		bool loop = true;                // Циклическое воспроизвденеие - true. Один раз - false
	};
}