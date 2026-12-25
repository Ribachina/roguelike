#pragma once

namespace XYZEngine
{
	enum class RenderLayer // Определяем порядок отрисовки
	{
		Environment = 0,
		Items = 1,
		EquippedWeapons = 2,
		Characters = 3,
		UI = 4
	};
}
