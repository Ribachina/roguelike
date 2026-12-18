#pragma once
#include <string>

namespace XYZRoguelike
{
	struct WeaponData
	{
		std::string name = "";        // Название оружие
		std::string textureName = ""; // Имя текстуры в ResourceSystem
		int damage = 0;               // Урон
		float attackRange = 0.f;      // Дальность атаки
		float attackCooldown = 0.5f;  // Перезарядка атаки
		int pixelWidth = 16;          // Ширина спрайта
		int pixelHeight = 5;          // Высота спрайта
		float swingAngle = 120.f;     // Ширина дуги взмаха

		float originX = 0.5f;       // Горизонтальная точка вращения
		float originY = 0.5f;       // Вертикальная точка вращения
		float rotationOffset = 0.f; // Поправка исходного угла текстуры
	};
}
