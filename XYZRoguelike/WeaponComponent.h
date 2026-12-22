#pragma once
#include <Component.h>
#include "WeaponData.h"
#include "AttackComponent.h"
#include "CharacterAnimationComponent.h"
#include <SpriteRendererComponent.h>

namespace XYZRoguelike
{
	class WeaponComponent : public XYZEngine::Component
	{
	  public:
		WeaponComponent(XYZEngine::GameObject* gameObject);

		void Update(float deltaTime) override;
		void Render() override;

		void SetWeaponObject(XYZEngine::GameObject* newWeapon); // Устаналиваем игровой объект оружия
		bool Equip(const WeaponData& newWeaponData);            // Экипируем оружие и обновляем характеристики
		const WeaponData& GetCurrentWeapon() const;             // Возвращает характеристики экипированного оружия

		bool HasWeapon() const;

		void SetWeaponVisible(bool visible); // Управляет видимостью экипированного оружия

	  private:
		WeaponData currentWeapon;                                     // Характеристики оружия
		AttackComponent* attack = nullptr;                            // Управление боевыми параметрами
		CharacterAnimationComponent* characterAnimation = nullptr;    // Управление параметрами взмаха
		XYZEngine::GameObject* weaponObject = nullptr;                // Дочерний объект оружия
		XYZEngine::SpriteRendererComponent* weaponRenderer = nullptr; // Отображение оружия

		bool hasWeapon = false; // Наличие оружия
	};
}
