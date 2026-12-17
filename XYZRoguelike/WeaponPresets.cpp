#include "WeaponPresets.h"

namespace XYZRoguelike
{
    namespace WeaponPresets
	{
		WeaponData CreateDagger()
		{
			WeaponData dagger;
			
			dagger.name = "Dagger";			// Название оружие
			dagger.textureName = "wall_01"; // Имя текстуры в ResourceSystem
			dagger.damage = 10;             // Урон
			dagger.attackRange = 40.f;      // Дальность атаки
			dagger.attackCooldown = 0.5f;   // Перезарядка атаки
			dagger.pixelWidth = 12;         // Ширина спрайта
			dagger.pixelHeight = 4;         // Высота спрайта
			dagger.weaponRadius = 16.f;     // Радиус взмаха
			dagger.swingAngle = 90.f;       // Ширина дуги взмаха
			return dagger;
		}
		WeaponData CreateSword()
		{
			WeaponData sword;
			
			sword.name = "Sword";				 // Название оружие
			sword.textureName = "wall_01";       // Имя текстуры в ResourceSystem
			sword.damage = 20;                   // Урон
			sword.attackRange = 50.f;            // Дальность атаки
			sword.attackCooldown = 0.7f;         // Перезарядка атаки
			sword.pixelWidth = 22;               // Ширина спрайта
			sword.pixelHeight = 5;               // Высота спрайта
			sword.weaponRadius = 22.f;           // Радиус взмаха
			sword.swingAngle = 120.f;            // Ширина дуги взмаха
			return sword;
		}
	}
}
