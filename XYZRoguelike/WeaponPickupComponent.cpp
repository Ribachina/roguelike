#include "WeaponPickupComponent.h"
#include <GameObject.h>
#include "WeaponData.h"
#include "Logger.h"
#include <ResourceSystem.h>
#include "WeaponComponent.h"
#include <TransformComponent.h>
#include <cmath>
#include <GameWorld.h>

namespace XYZRoguelike
{
	WeaponPickupComponent::WeaponPickupComponent(XYZEngine::GameObject* gameObject) 
		: Component(gameObject)
	{
		renderer = gameObject->GetComponent<XYZEngine::SpriteRendererComponent>();
		if (renderer != nullptr)
		{
			renderer->SetEnabled(false);
		}
		transform = gameObject->GetComponent<XYZEngine::TransformComponent>();
	}
	void WeaponPickupComponent::Update(float deltaTime)
	{

	}
	void WeaponPickupComponent::Render()
	{

	}
	bool WeaponPickupComponent::SetWeaponData(const WeaponData& newWeaponData)
	{
		if (renderer == nullptr || transform == nullptr)
		{
			LOG_WARNING("Cannot initialize weapon pickup: required components are missing!");
			return false;
		}
		if (newWeaponData.name.empty() || newWeaponData.textureName.empty() || newWeaponData.pixelHeight <= 0 || newWeaponData.pixelWidth <= 0)
		{
			LOG_WARNING("Invalid weapon pickup parameters");
			return false;
		}
		
		auto texture = XYZEngine::ResourceSystem::Instance()->GetTextureShared(newWeaponData.textureName);
		if (texture == nullptr)
		{
			LOG_WARNING("Pickup weapon texture not found!");
			return false;
		}

		weaponData = newWeaponData;
		renderer->SetTexture(*texture);
		renderer->SetPixelSize(newWeaponData.pixelWidth, newWeaponData.pixelHeight);
		isAvailable = true;
		renderer->SetEnabled(true);
		
		return true;
	}
	bool WeaponPickupComponent::TryPickup(XYZEngine::GameObject* character)
	{
		if (!isAvailable || character == nullptr)
		{
			return false;
		}

		auto weapon = character->GetComponent<WeaponComponent>();
		if (weapon == nullptr)
		{
			return false;
		}
		
		auto transformCharacter = character->GetComponent<XYZEngine::TransformComponent>();
		if (transformCharacter == nullptr || transform == nullptr)
		{
			return false;
		}
		
		auto characterPosition = transformCharacter->GetWorldPosition();
		auto weaponPosition = transform->GetWorldPosition();

		float dx = weaponPosition.x - characterPosition.x;
		float dy = weaponPosition.y - characterPosition.y;
		float distance = std::sqrt(dx * dx + dy * dy);
		if (distance > pickupRange)
		{
			return false;
		}
		
		const bool hadWeapon = weapon->HasWeapon(); // Проверяем наличия экипированного оружия
		WeaponData previousWeapon;
		if (hadWeapon)
		{
			previousWeapon = weapon->GetCurrentWeapon(); // Сохраняем копию характеристик прошлого оружия
		}
		
		if (!weapon->Equip(weaponData))
		{
			return false;
		}

		if (hadWeapon) // Заменяем лежащее оружие - экипированным
		{
			const bool success = SetWeaponData(previousWeapon);
			if (success)
			{
				LOG_INFO("Weapon dropped: " + previousWeapon.name);
			}
			
			return success;
		}

		// Если персонаж был без оружия, то удаляем подобранный предмет
		isAvailable = false;
		XYZEngine::GameWorld::Instance()->DestroyGameObject(gameObject);
		
		return true;
	}
	const WeaponData& WeaponPickupComponent::GetWeaponData() const
	{
		return weaponData;
	}
}
