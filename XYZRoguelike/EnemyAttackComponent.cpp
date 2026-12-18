#include "EnemyAttackComponent.h"
#include "PlayerSearchComponent.h"
#include "AttackComponent.h"
#include "CharacterAnimationComponent.h"
#include "GameObject.h"
#include <TransformComponent.h>

namespace XYZRoguelike
{
	EnemyAttackComponent::EnemyAttackComponent(XYZEngine::GameObject* gameObject) : Component(gameObject)
	{
	}

	void EnemyAttackComponent::SetPlayerSearch(PlayerSearchComponent* newPlayerSearch)
	{
		playerSearch = newPlayerSearch;
	}

	void EnemyAttackComponent::SetAttack(AttackComponent* newAttack)
	{
		attack = newAttack;
	}

	void EnemyAttackComponent::Update(float deltaTime)
	{
		if (playerSearch == nullptr || attack == nullptr)
		{
			return;
		}

		XYZEngine::GameObject* target = playerSearch->GetTarget();
		if (target == nullptr)
		{
			return;
		}

		if (attack->TryAttack(target)) // Запускаем анимацию только при успешной атаке
		{
			auto attackAnimation = gameObject->GetComponent<CharacterAnimationComponent>();
			if (attackAnimation != nullptr)
			{
				auto enemyTransform = gameObject->GetComponent<XYZEngine::TransformComponent>();
				auto targetTransform = target->GetComponent<XYZEngine::TransformComponent>();

				if (enemyTransform != nullptr && targetTransform != nullptr)
				{
					// Поворачиваем врага к цели перед атакой, даже если скорость == 0
					XYZEngine::Vector2Df toTarget = targetTransform->GetWorldPosition() - enemyTransform->GetWorldPosition();
					attackAnimation->SetDirectionFromVector(toTarget);
				}

				attackAnimation->PlayAttack();
			}
			
			
		}
	}

	void EnemyAttackComponent::Render()
	{
	}
}