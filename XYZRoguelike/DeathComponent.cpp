#include "DeathComponent.h"
#include "CharacterStatsComponent.h"
#include <GameObject.h>
#include "GameWorld.h"
#include "Logger.h"
#include "PlayerControllerComponent.h"
#include "EnemyChaseComponent.h"
#include "EnemyAttackComponent.h"
#include "AttackComponent.h"
#include "RigidbodyComponent.h"
#include "ColliderComponent.h"
#include "CharacterAnimationComponent.h"
#include "WeaponComponent.h"
#include "PlayerSearchComponent.h"

namespace XYZRoguelike
{
	DeathComponent::DeathComponent(XYZEngine::GameObject* gameObject) : Component(gameObject)
	{
		stats = gameObject->GetComponent<CharacterStatsComponent>();
	}

	void DeathComponent::SetDestroyOnDeath(bool newDestroyOnDeath)
	{
		destroyOnDeath = newDestroyOnDeath;
	}

	void DeathComponent::Update(float deltaTime)
	{
		if (stats == nullptr)
		{
			return;
		}

		if (!isDeathStarted)
		{
			if (stats->IsDead())
			{
				Die();
			}
			return;
		}

		// Если удаление отключено, оставляем тело персонажа на уровне
		if (!destroyOnDeath)
		{
			return;
		}

		// Удаляем объект только после завершения анимации
		auto animation = gameObject->GetComponent<CharacterAnimationComponent>();
		if (animation == nullptr || animation->IsDeathAnimationFinished())
		{
			SetEnabled(false);
			XYZEngine::GameWorld::Instance()->DestroyGameObject(gameObject);
		}
	}
	void DeathComponent::Render()
	{
	}
	void DeathComponent::Die() // Отвечает за начало процесса смерти
	{
		isDeathStarted = true;

		LOG_INFO(gameObject->GetName() + " died");

		DisableCharacterComponents();

		auto animationDeath = gameObject->GetComponent<CharacterAnimationComponent>();
		if (animationDeath != nullptr)
		{
			animationDeath->PlayDeath();
		}
	}
	void DeathComponent::DisableCharacterComponents()
	{
		auto controller = gameObject->GetComponent<PlayerControllerComponent>();
		if (controller != nullptr)
		{
			controller->SetEnabled(false);
		}

		auto chase = gameObject->GetComponent<EnemyChaseComponent>();
		if (chase != nullptr)
		{
			chase->SetEnabled(false);
		}

		auto playerSearch = gameObject->GetComponent<PlayerSearchComponent>();
		if (playerSearch != nullptr)
		{
			playerSearch->SetEnabled(false);
		}

		auto enemyAttack = gameObject->GetComponent<EnemyAttackComponent>();
		if (enemyAttack != nullptr)
		{
			enemyAttack->SetEnabled(false);
		}

		auto attack = gameObject->GetComponent<AttackComponent>();
		if (attack != nullptr)
		{
			attack->SetEnabled(false);
		}

		auto rigidbody = gameObject->GetComponent<XYZEngine::RigidbodyComponent>();
		if (rigidbody != nullptr)
		{
			rigidbody->SetLinearVelocity({0.f, 0.f});
			rigidbody->SetAngleVelocity(0.f);
			rigidbody->SetEnabled(false);
		}

		auto collider = gameObject->GetComponent<XYZEngine::ColliderComponent>();
		if (collider != nullptr)
		{
			collider->SetEnabled(false);
		}

		auto weapon = gameObject->GetComponent<WeaponComponent>(); // Скрываем оружие у персонажа после смерти
		if (weapon != nullptr)
		{
			weapon->SetWeaponVisible(false);
		}
	}
}
