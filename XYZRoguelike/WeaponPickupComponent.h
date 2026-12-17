#pragma once
#include <Component.h>
#include "WeaponData.h"
#include <SpriteRendererComponent.h>
#include <TransformComponent.h>

namespace XYZRoguelike
{
	class WeaponPickupComponent : public XYZEngine::Component
	{
	  public:
		WeaponPickupComponent(XYZEngine::GameObject* gameObject);

		void Update(float deltaTime) override;
		void Render() override;

		bool SetWeaponData(const WeaponData& newWeaponData); // Установка характеристик и вида оружия
		bool TryPickup(XYZEngine::GameObject* character);	 // Пытаемся передать оружие игроку

		const WeaponData& GetWeaponData() const;			 // Возвращаем характеристики оружия

		private:
		WeaponData weaponData;
		XYZEngine::SpriteRendererComponent* renderer = nullptr;
		XYZEngine::TransformComponent* transform = nullptr;
		float pickupRange = 32.f;
		bool isAvailable = false;
	};
}

