#include "WeaponComponent.h"
#include <GameObject.h>
#include <ResourceSystem.h>
#include "Logger.h"

namespace XYZRoguelike
{
	WeaponComponent::WeaponComponent(XYZEngine::GameObject* gameObject) : Component(gameObject)
	{
		attack = gameObject->GetComponent<AttackComponent>();
		characterAnimation = gameObject->GetComponent<CharacterAnimationComponent>();

		if (attack != nullptr)
		{
			attack->SetEnabled(false);
		}
		else
		{
			LOG_WARNING("AttackComponent not found!");
		}
	}
	void WeaponComponent::Update(float deltaTime)
	{
	}
	void WeaponComponent::Render()
	{
	}
	void WeaponComponent::SetWeaponObject(XYZEngine::GameObject* newWeapon)
	{
		weaponObject = newWeapon;
		weaponRenderer = nullptr;
		if (weaponObject == nullptr)
		{
			return;
		}

		weaponRenderer = weaponObject->GetComponent<XYZEngine::SpriteRendererComponent>();

		if (weaponRenderer != nullptr)
		{
			weaponRenderer->SetEnabled(hasWeapon);
		}
	}
	bool WeaponComponent::Equip(const WeaponData& newWeaponData)
	{
		if (weaponRenderer == nullptr || attack == nullptr || characterAnimation == nullptr)
		{
			LOG_WARNING("Cannot equip weapon: required components are missing");
			return false;
		}

		if (newWeaponData.name.empty() || newWeaponData.textureName.empty() || newWeaponData.damage < 0 || newWeaponData.attackRange <= 0 ||
		    newWeaponData.attackCooldown < 0.4f || newWeaponData.pixelWidth <= 0 || newWeaponData.pixelHeight <= 0 || newWeaponData.swingAngle <= 0.f ||
		    newWeaponData.swingAngle > 360.f)
		{
			LOG_WARNING("Invalid weapon parameters");
			return false;
		}

		auto texture = XYZEngine::ResourceSystem::Instance()->GetTextureShared(newWeaponData.textureName);
		if (texture == nullptr)
		{
			LOG_WARNING("Weapon texture not found!");
			return false;
		}

		currentWeapon = newWeaponData;
		weaponRenderer->SetTexture(*texture);
		weaponRenderer->SetPixelSize(newWeaponData.pixelWidth, newWeaponData.pixelHeight);
		weaponRenderer->SetOrigin(newWeaponData.originX, newWeaponData.originY);

		attack->SetDamage(newWeaponData.damage);
		attack->SetAttackRange(newWeaponData.attackRange);
		attack->SetAttackCooldown(newWeaponData.attackCooldown);

		characterAnimation->SetSwingAngle(newWeaponData.swingAngle);
		characterAnimation->SetRotationOffset(newWeaponData.rotationOffset);

		LOG_INFO("Weapon equipped: " + currentWeapon.name);

		hasWeapon = true;
		weaponRenderer->SetEnabled(true);
		attack->SetEnabled(true);

		return true;
	}
	const WeaponData& WeaponComponent::GetCurrentWeapon() const
	{
		return currentWeapon;
	}
	bool WeaponComponent::HasWeapon() const
	{
		return hasWeapon;
	}
	void WeaponComponent::SetWeaponVisible(bool visible)
	{
		if (weaponRenderer == nullptr)
		{
			return;
		}

		weaponRenderer->SetEnabled(visible && hasWeapon); // Отображаем оружие только при наличии и разрешённой видимости
	}
}
