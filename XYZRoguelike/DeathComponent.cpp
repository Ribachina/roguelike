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

namespace XYZRoguelike
{
	DeathComponent::DeathComponent(XYZEngine::GameObject* gameObject) 
		: Component(gameObject)
	{
		stats = gameObject->GetComponent<CharacterStatsComponent>();
	}

	void DeathComponent::SetDestroyOnDeath(bool newDestroyOnDeath)
	{
		destroyOnDeath = newDestroyOnDeath;
	}

	void DeathComponent::Update(float deltaTime)
	{
		if (stats == nullptr || isDeathStarted)
		{
			return;
		}
		if (stats->IsDead())
		{
			Die();
		}
	}
	void DeathComponent::Render()
	{

	}
	void DeathComponent::Die()
	{
		isDeathStarted = true;

		LOG_INFO(gameObject->GetName() + " died");

		DisableCharacterComponents();
		
		if (destroyOnDeath)
		{
			XYZEngine::GameWorld::Instance()->DestroyGameObject(gameObject);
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
	}
} // namespace XYZRoguelike
