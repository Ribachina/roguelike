#include "RatEnemy.h"
#include "GameObject.h"
#include "ResourceSystem.h"
#include "SpriteRendererComponent.h"
#include "TransformComponent.h"
#include "RigidbodyComponent.h"
#include "SpriteColliderComponent.h"
#include "PlayerSearchComponent.h"
#include "EnemyChaseComponent.h"
#include "CharacterStatsComponent.h"
#include "AnimationComponent.h"
#include "CharacterAnimationComponent.h"

namespace XYZRoguelike
{
	RatEnemy::RatEnemy() : Enemy()
	{
		auto renderer = gameObject->AddComponent<XYZEngine::SpriteRendererComponent>(); // Визуал крысы
		renderer->SetTexture(*XYZEngine::ResourceSystem::Instance()->GetTextureShared("rat"));
		renderer->SetPixelSize(24, 24);

		auto ratAnimation = gameObject->AddComponent<XYZEngine::AnimationComponent>();
		ratAnimation->AddAnimation("IdleDown", {"rat_idle_down", 1, 0.2f, true});
		ratAnimation->AddAnimation("IdleSide", {"rat_idle_side", 1, 0.2f, true});
		ratAnimation->AddAnimation("IdleUp", {"rat_idle_up", 1, 0.2f, true});

		ratAnimation->AddAnimation("WalkDown", {"rat_walk_down", 4, 0.2f, true});
		ratAnimation->AddAnimation("WalkSide", {"rat_walk_side", 4, 0.2f, true});
		ratAnimation->AddAnimation("WalkUp", {"rat_walk_up", 4, 0.2f, true});

		ratAnimation->AddAnimation("AttackDown", {"rat_attack_down", 4, 0.1f, false});
		ratAnimation->AddAnimation("AttackUp", {"rat_attack_up", 4, 0.1f, false});
		ratAnimation->AddAnimation("AttackSide", {"rat_attack_side", 4, 0.1f, false});

		ratAnimation->AddAnimation("Death", {"rat_death", 4, 0.2f, false});

		ratAnimation->Play("IdleDown");

		auto rigidbody = gameObject->AddComponent<XYZEngine::RigidbodyComponent>(); // Тело для движения

		auto collider = gameObject->AddComponent<XYZEngine::SpriteColliderComponent>(); // Коллайдер для столкновений

		auto transform = gameObject->GetComponent<XYZEngine::TransformComponent>(); // Начальная позиция
		transform->MoveBy({200.f, 200.f});

		SetupAI(200.f, 100.f);      // Радиус обнаружения и скорость
		SetupStats(50, 5, false);   // Здоровье и броня, и труп остаётся на земле
		SetupAttack(20, 30.f, 1.f); // Урон, радиуас атаки, перезарядка атаки
		SetupEnemyAttack();

		gameObject->AddComponent<CharacterAnimationComponent>(); // Компопнент выбирает анимацию и направление крысы
	}
}