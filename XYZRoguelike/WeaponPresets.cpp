#include "WeaponPresets.h"

namespace XYZRoguelike
{
    namespace WeaponPresets
	{
		WeaponData CreateDagger()
		{
			WeaponData dagger;
			
			dagger.name = "Dagger";			// Название оружие
			dagger.textureName = "dagger"; // Имя текстуры в ResourceSystem
			dagger.damage = 10;             // Урон
			dagger.attackRange = 40.f;      // Дальность атаки
			dagger.attackCooldown = 0.5f;   // Перезарядка атаки
			dagger.pixelWidth = 12;         // Ширина спрайта
			dagger.pixelHeight = 12;         // Высота спрайта
			dagger.swingAngle = 90.f;       // Ширина дуги взмаха
			dagger.originX = 0.8f;
			dagger.originY = 0.8f;
			dagger.rotationOffset = -135.f;
			return dagger;
		}
		WeaponData CreateSword()
		{
			WeaponData sword;
			
			sword.name = "Sword";				 // Название оружие
			sword.textureName = "sword";       // Имя текстуры в ResourceSystem
			sword.damage = 20;                   // Урон
			sword.attackRange = 50.f;            // Дальность атаки
			sword.attackCooldown = 0.7f;         // Перезарядка атаки
			sword.pixelWidth = 20;               // Ширина спрайта
			sword.pixelHeight = 20;               // Высота спрайта
			sword.swingAngle = 120.f;            // Ширина дуги взмаха
			sword.originX = 0.2f;
			sword.originY = 0.8f;
			sword.rotationOffset = -45.f;
			return sword;
		}
	}
}
